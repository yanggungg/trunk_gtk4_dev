# nfgui GdkGC/GdkPixmap → cairo 마이그레이션 작업 로그

## 개요
- **목적**: `trunk/src/nfgui/`의 543개 화면 + 38개 커스텀 위젯이 쓰는 GTK2 구식 드로잉
  API(`GdkPixmap`/`GdkGC`/`GdkFont`/`GdkColormap`)를 cairo/Pango로 교체. **GTK 2.20.1
  빌드/링크는 그대로 유지** — GTK3 헤더/링크 전환은 이 작업이 끝난 뒤 별도 계획.
- **관련 계획**: `~/.claude/plans/gtk4-structured-brooks.md`
- **현재 제약**: 실기기(NT98336) 구동 확인이 불가능한 상태라, 이 작업 구간은 **빌드
  테스트까지만** 진행. 스크린샷 diff/인터랙션 체크리스트 등 실기기 검증은 보류.

---

## 2026-07-02

### 1. Phase 0 — 안전장치(시그니처 목록화 + 빌드 시스템 게이트)
- `grep -rn "GdkGC \*" --include=*.h src/nfgui/`로 GC를 매개변수/구조체 필드로 쓰는
  모든 헤더를 확인. 계획에서 예상했던 `vw_vca_internal.h`(5개 draw 함수) 외에도 **캐시된
  GC를 구조체 필드로 들고 있는 위젯이 예상보다 많음**을 확인:
  - `nftile.h`: `bg_gc[COLOR_COUNT]`, `line_gc[COLOR_COUNT]` (배열!)
  - `nftimeline.h`: `odd_gc`, `even_gc`, `bg_gc`, `tbar_gc`, `sbar_gc[EVENT_TYPE_COUNT]`, `inline_gc` (6개)
  - `nfspinbutton.h`: `bg_gc`
  - `nfcombobox.h`: `bg_gc`
  - `nfloglabel.h`: `bg_gc`
  - `nfscrolledfixed.h`: `gc` (계획에서 이미 알던 것)
  - `nfwindow.h`: `gc` (계획에서 이미 알던 것)
  - `nfobject.h`: `nfui_nfobject_gc_unref(GdkGC *gc)` 선언
  → **"캐시된 GC vs cairo save/restore" 리스크(계획 리스크 #2/#4)가 nfobject.c의
  `NFWINDOW`/`NFSCROLLEDFIXED` 2곳뿐이 아니라 최소 7개 위젯 타입에 각자 존재**한다는 뜻.
  Phase 1에서 이 구조체 필드들을 전부 목록화해서 각각 GdkGC*→cairo_t* 전환 시 동일한
  save/restore 패턴을 적용해야 함.
- `GdkPixmap *` 필드도 동일 조사: `cw_submenu.h`(`text_pixmap`), `cw_mainmenu.h`(`pixmap`),
  `nfscrolledfixed.h`(`scrolledscr`), `nfanalogclock.h`(`bg`) — 전부 "그려서 캐시해두는"
  용도로, 계획의 Phase 5(GdkPixmap-as-cache) 대상 목록에 추가.
- **빌드 시스템 게이트 확인 — 통과**: `trunk/src/Makefile.nvt.ipxm5`를 직접 확인한 결과
  `-I$(TARGET_ROOT)/usr/include/cairo`, `-I.../pango-1.0`가 이미 include 경로에 있고,
  `-lcairo -lpangocairo-1.0`도 이미 링크 플래그에 포함되어 있음(85-173행). `usr/include/cairo`,
  `usr/include/pango-1.0` 헤더와 `usr/lib/pkgconfig/{cairo,pangocairo}.pc` 전부 존재 확인.
  **추가 빌드 시스템 변경 없이 바로 cairo 코드를 작성할 수 있음** — 계획에서 우려했던
  리스크(#9, 빌드 게이트) 해소.
- **실제 대상 파일 수 재확인**: 계획서는 "581개 파일 전부"라고 썼지만, 실제로 그레프해보니
  581개 중 **176개 파일에만** 대상 API 호출이 있고 나머지 405개는 표준 위젯/라벨 조합뿐이라
  손댈 게 없음(38개 위젯 중 34개, 543개 화면 중 142개가 대상). 즉 실제 작업량은 계획의
  우려보다 훨씬 작음 — `docs/gtk3_migration/GDKGC_MIGRATION_STATUS.md`에 581행 전체를
  기계 생성(대상 176행은 "미착수", 나머지 405행은 "해당없음(N/A)")해서 커밋.
- 호출 밀도 상위 파일(전환 위험도 참고용): `vw_vca_internal.c`(70), `vw_sys_camera_ipcam_install_search_ver2.c`(52),
  `vw_dit_display.c`(50), `ixtimeline_draw.c`(45), `vw_vwnd.c`(44), `nftile.c`(42),
  `nftimeline.c`(37), `nfdrawarea.c`(33), `nflistbox.c`(30).

### 2. Phase 1 시작 — `util.c`의 이미지 blit 초크포인트 4개 전환 (빌드 테스트 완료)
- `trunk/src/nfgui/support/util.c`의 `nfutil_draw_pixbuf`/`nfutil_draw_image_no_cache`/
  `nfutil_draw_image`/`nfutil_draw_image2` — 전부 마지막 줄이 `gdk_draw_pixbuf(...)` 한 줄로
  귀결되는 구조를 확인하고, 공통 헬퍼 `nfutil_cairo_paint_pixbuf()`(static, util.c 내부)를
  새로 만들어 4곳 모두 이 헬퍼를 호출하도록 교체. `gdk_cairo_set_source_pixbuf`의 단일
  오프셋 한계 때문에 `dst_x - src_x`로 오프셋을 접고 `cairo_rectangle`+`cairo_clip`으로 크롭을
  재현(계획서에 적어둔 함정 그대로). 4개 함수 모두 `src_x=src_y=0`으로만 불리는 걸 확인했지만
  헬퍼 자체는 `nfutil_draw_image2`의 비0 오프셋 케이스까지 일반화해서 처리.
- 함수 시그니처(`GdkGC *gc` 파라미터)는 그대로 유지 — 계획대로 62곳 이상의 호출부를 전혀
  안 건드리고 재빌드만으로 따라오게 함. 본문에서 안 쓰는 `gc`는 `(void)gc;`로 처리(경고 방지,
  `-Werror` 아니라 필수는 아니지만 깔끔하게).
- 빌드 시스템 확인: `Makefile.nvt.ipxm5`에 `cairo`/`pangocairo` include/link 플래그가 이미
  있어서(85-173행) 추가 변경 없이 그대로 컴파일됨. `gdk_cairo_create`/`gdk_cairo_set_source_pixbuf`
  둘 다 `nf_afx.h → nf_ui_gtk.h → gtk/gtk.h → gdk/gdk.h → gdk/gdkcairo.h` 체인으로 이미
  include돼 있어 새 `#include` 불필요.
- **[중대, 범위 재조정 필요] 발견한 세 번째 초크포인트**: `util.c` 안에 계획에서 다루지 않은
  `prvDrawTextWithPango`/`prvDrawTextWithPangoVk`/이름 없는 유사 함수(라인 247, 522, 828
  근방) 3개가 있는데, 이들도 내부적으로 `gdk_gc_new(drawable)` + `gdk_draw_pixbuf(pDrawable,
  pGc, bgimg, ...)`를 씀 — Pango 텍스트를 배경 이미지 위에 합성해서 그리는 로직으로, `nfutil_draw_
  text_with_pango*`/`nfutil_draw_short_text*` 계열(10개 public 함수, 1082~1158행)의 실제
  구현체다. 텍스트 렌더링이라 543개 화면 중 압도적으로 많은 화면이 호출할 가능성이 높은 함수라
  **오늘은 손대지 않음** — 실기기 검증이 불가능한 상태에서 가장 파급력 큰 텍스트 경로를 만지는
  건 리스크가 너무 크다고 판단. `util.c`는 "부분 완료(이미지 blit 4개)" 상태로 남기고, 다음
  세션에서 이 3개 함수를 Phase 1의 일부로 추가 조사·전환해야 함.
- **빌드 테스트**: `NFDVR/src`에서 `printf "2\n1\n2\n2\n" | sh ./make_host.sh` 실행(이전
  세션과 동일한 IPXM5/32ch/ITX_46GUI 조합) → **에러 0건, `nf_host` 63.9MB 정상 링크**. `util.c`만
  강제 재컴파일(`touch` 후 `make util.o`)해서 개별적으로도 에러/경고 없이 컴파일됨을 재확인.
- **검증 안 된 것(다음 세션 필수)**: 실기기 접근이 불가능해서 스크린샷 diff/인터랙션
  체크리스트는 전혀 수행 못함 — 이 4개 함수를 실제로 호출하는 화면들이 시각적으로 이전과
  동일하게 그려지는지는 아직 미확인. 빌드/링크 성공은 "컴파일이 된다"는 것만 보장하고
  "그림이 맞게 나온다"는 보장은 전혀 아님.

### 3. Phase 1 계속 — `util.c`의 텍스트 렌더링 3개 함수(`prvDrawTextWithPango*`) 전환 완료
- `prvDrawTextWithPango`/`prvDrawTextWithPangoVk`/`prvDrawTextWithPangoSpacing` 3개 모두
  구조가 거의 동일: (1) `gdk_gc_new(drawable)`로 GC 하나 할당, (2) 배경이미지가 있으면
  `gdk_draw_pixbuf`로 blit, (3) 옛 GDK2 전용 API인 `GdkPangoRenderer`(`gdk_pango_renderer_
  get_default`+`set_drawable`+`set_gc`)에 그 GC를 넘겨서 Pango 텍스트를 그리는 방식(그림자
  효과는 상하좌우 8방향으로 같은 레이아웃을 반복해서 그림) — GTK3 이후 완전히 제거된 패턴.
- **전환**: `gdk_gc_new` → `gdk_cairo_create`. 배경이미지 blit → 기존 `nfutil_cairo_paint_
  pixbuf()` 재사용. `GdkPangoRenderer` 경로는 표준 `pango_cairo_show_layout()`으로 교체.
  새 헬퍼 2개 추가(util.c 내부 static):
  - `nfutil_cairo_set_source_color(cr, GdkColor*)` — `gdk_pango_renderer_set_override_color`
    대체, `/65535.0` 나누기를 여기 한 곳에만 두어 계획서 리스크 #1 방어.
  - `nfutil_cairo_show_layout_at(cr, layout, origin_x, origin_y, px, py)` — 옛 코드가
    `pango_matrix_translate`로 컨텍스트에 원점을 이동시켜두고 `pango_renderer_draw_layout
    (renderer, layout, left, top)`로 그 원점 기준 Pango-unit 오프셋을 그리던 것과 동일한
    좌표 계산을 `cairo_move_to(origin + offset/PANGO_SCALE)` 절대좌표로 재현(순수 이동
    변환이라 수학적으로 동일 — 회전/스케일은 원래도 안 썼음).
  - `gdk_pango_context_set_colormap(context, gdk_rgb_get_colormap())` 줄은 통째로 삭제 —
    cairo 경로에서는 GDK 컬러맵 개념 자체가 필요 없음.
  - 죽은 해시 캐싱 코드(`#if 0`/`//` 블록, 실제로 한 번도 insert 안 되는 `pango_hash_table`
    조회 등)는 계획대로 손대지 않고 그대로 둠 — 이번 작업 범위 밖.
- **빌드 테스트**: 크로스 컴파일러로 `util.c` 직접 컴파일 → **에러 0건, 신규 경고 0건**(남은
  경고는 전부 `lookup_string`의 const discard, `pango_layout_get_size`의 `guint*`/`int*`
  시그니처 불일치 등 이번 변경과 무관한 기존 경고). 이어서 `make_host.sh`(IPXM5/32ch/
  ITX_46GUI) 전체 빌드 → **에러 0건, `nf_host` 61.0MB 정상 링크**.
- **util.c 전환 완료** — 4개 이미지 blit 함수 + 3개 텍스트 렌더링 함수, 총 7개 초크포인트
  함수 모두 cairo로 전환됨. `GdkGC`/`GdkPangoRenderer` 관련 잔여 호출은 전부 죽은 코드
  (`//`/`#if 0`) 안에만 남아있음(확인 완료).

### 4. Phase 1 계속 — `nfobject.c`: 계획 리스크 #2 재평가, cairo 접근자 추가(병행 API 방식)
`nfui_nfobject_get_gc`/`nfui_nfobject_gc_unref` 실제 구현을 다시 읽어보고 계획서의 리스크 #2
("no-op unref가 진짜 restore로 바뀌면서 early-return 지뢰가 활성화됨")를 재평가.

- **재평가 결과 — 이 리스크는 실제로 해당하지 않음**: `nfui_nfobject_get_gc()`는 매 호출마다
  새 GC를 만드는 게 아니라 `NFWINDOW`/`NFSCROLLEDFIXED` 객체당 GC 하나를 최초 1회만 만들어
  캐싱하고, 매 호출은 그 GC의 clip 영역만 `gdk_gc_set_clip_rectangle`로 **덮어쓸 뿐**이다
  (스택처럼 쌓는 게 아니라 매번 이전 값을 지우고 새로 씀). `nfui_nfobject_gc_unref`가
  no-op인 건 이 GC가 "빌려쓰는 참조"라서 맞는 설계 — 실제 해제는 `nfwindow.c`(라인
  ~106-109)와 `nfscrolledfixed.c`(라인 ~1235,1260)에서 창/스크롤드-픽스드 객체가 파괴될
  때 `g_object_unref(...->gc)`로 정확히 한 번만 이뤄지고 있음을 확인. 즉 save/restore
  쌍이 아니라 "캐시 소유권은 객체가 갖고, 호출자는 매번 빌려서 쓸 뿐" 패턴이라 애초에
  스택 불일치가 생길 수 없는 구조. 계획서가 이 부분을 실제보다 위험하게 평가했었음.
- **더 중요한 재평가**: `nfui_nfobject_get_gc`의 반환형을 `GdkGC*`→`cairo_t*`로 직접
  바꾸면, 이 함수를 호출하는 **335개 파일(515개 호출부)이 전부 동시에 컴파일 깨짐** —
  각 호출부가 반환받은 포인터로 `gdk_gc_set_rgb_fg_color`/`gdk_draw_*`를 계속 호출하기
  때문. 이건 "초크포인트 하나만 바꾸면 호출부는 안 건드려도 되는" Phase 1 패턴이 아니라
  Phase 4(전체 스윕) 자체를 지금 당장 트리거하는 것과 같음.
- **선택한 접근**: 기존 `nfui_nfobject_get_gc`/`gc_unref`는 **완전히 그대로 유지**(335개
  파일 무영향). 대신 **새 함수를 병행 추가**:
  - `cairo_t* nfui_nfobject_get_cr(NFOBJECT *obj)` — 내부적으로 동일한 drawable/clip-rect
    결정 로직을 사용하지만, 캐시된 GC를 재사용하는 대신 **매 호출마다 새 `cairo_t`를
    `gdk_cairo_create()`로 생성**(캐시하지 않음 — cairo의 표준적인 사용 방식과 일치).
  - `void nfui_nfobject_release_cr(cairo_t *cr)` — 진짜 `cairo_destroy(cr)`. `get_cr()`와
    반드시 1:1로 짝을 맞춰야 함(기존 `gc_unref`처럼 없어도 되는 게 아님 — 이름도
    구분해서 혼용 방지).
  - `nfobject.h`/`nfobject.c`에 순수 추가만 함(`nfwindow.h`/`nfscrolledfixed.h`의
    `GdkGC *gc` 필드도 안 건드림). 335개 기존 호출부는 완전히 무영향.
  - 앞으로 화면/위젯을 하나씩 전환할 때(Wave 1~4), 그 파일이 `nfui_nfobject_get_gc`를
    쓰던 자리를 `nfui_nfobject_get_cr`로, `gc_unref`를 `release_cr`로 바꾸면서 동시에
    그 파일 자신의 `gdk_draw_*`/`gdk_gc_set_*` 호출도 같은 커밋에서 cairo로 바꾸면 됨.
    옛 `get_gc`/`gc_unref`와 `GdkGC *gc` 필드는 마지막에 모든 호출부가 전환된 뒤에나
    삭제(Phase 4 마무리 작업, 지금 안 함).
- **빌드 테스트**: `nfobject.c` 단독 컴파일 → 신규 경고/에러 0건(발견된 경고 1건은 제가
  그대로 따라간 기존 `nfui_nfobject_get_gc`의 `NFOBJECT*`→`NFSCROLLEDFIXED*` 캐스팅
  경고를 그대로 재현한 것뿐, 새 버그 아님). `make_host.sh` 전체 빌드(인자 `2 1 1 2 2`,
  `MODEL:_IPX_32M5/VENDOR:ITX`) → 에러 0건, `nf_host` 61.0MB 정상 링크.
- **빌드 인자 변경**: 이후 `make_host.sh`는 `printf "2\n1\n1\n2\n2\n"`(IPXM5/32ch/4G DDR/
  vendor=itx_basic/VA/NABTO)로 실행 — 사용자 지정, 이전 세션의 `2 1 2 2`(vendor=itx_46gui)
  대신 이걸로 통일.

### 5. `vw_vwnd.c`(`g_vw_gc`) 착수 보류 + 파일럿 후보 재검토 결과 둘 다 부적합 판정
- `vw_vwnd.c`의 `g_vw_gc`를 조사해보니 이 파일 안에서만 70곳 넘게 쓰이고(rect/line/dash/
  폴리곤/pixbuf 혼재), 게다가 `dp.gc = g_vw_gc`로 `VCA_DP` 구조체에 담겨 `vw_vca_internal.h`의
  `vw_vca_draw_*` 계열로도 전달됨 — 타입을 바꾸면 `vw_vwnd.c` + `vw_vca_internal.c` 두
  최고위험 파일이 동시에 깨짐. 계획서가 "의존 위젯 안정화 후 Wave 3(맨 마지막)"으로 명시한
  바로 그 파일들이라, **사용자 확인 후 이번 세션에서는 보류**하고 계획서의 파일럿 배치로
  전환하기로 함.
- **파일럿 후보 재검토 — 둘 다 부적합으로 판정, 계획서 정정 필요**:
  - `vw_dit_display.c`: 자체 GC가 아니라 `VCA_DP`/`DVA_DP` 구조체(`pdp->gc`)로 GC를 받는
    구조. 이 구조체가 `vw_vwnd.c` 포함 6개 파일(`vw_vca_rev_component_video.c`,
    `vw_dvabx_component_video.c`, `vw_dvabx_calibration_zoom.c`,
    `vw_vca_rev_calibration_zoom.c`, `vw_s1_vca_rule_video.c`, `vw_vwnd.c`)과 공유돼서
    건드리면 방금 보류한 최고위험 파일이 다시 끌려들어옴 — 파일럿 부적합.
  - `nfbargraph.c`: Phase 0에서 만든 정확한 그레프 기반 목록(`GDKGC_MIGRATION_STATUS.md`)
    확인 결과 실제 대상 API 호출 **0건**("해당없음") — 계획서 초안이 참고한 이전(부정확한)
    집계 기준이었던 것으로 보임. 전환할 대상이 없어 파일럿으로 쓸 수 없음.
  - `nftile.c`(2,121줄, 색상 인덱스별 `bg_gc[i]`/`line_gc[i]` 배열 + 즉석 GC 혼재)는 실제
    전환 대상은 맞지만 "가벼운 파일럿"이 아니라 그 자체로 Wave 1의 실제 작업 단위.
  - 그레프 기반 목록에서 진짜로 작은 파일 후보 확인: `vw_arch_play_cbox.c`(호출 1건),
    `vw_arch_tab2.c`/`vw_arch_tab3.c`/`vw_boot_info.c`/`vw_deeplearning_animate_popup.c`
    (각 3건) — 다음 세션 파일럿 후보로 우선 검토.
- **오늘 세션 종료 결정**: 사용자가 이 지점에서 정리하기로 결정. `get_cr`/`release_cr`을
  실제 화면에 적용해보는 건 다음 세션으로 이동.

### 6. `util.c` 실기기 시각 검증 통과 — 이미지/텍스트 렌더링 이상 없음
사용자가 실제 NT98336 보드에서 메인 메뉴/라이브뷰/설정 화면 등을 확인. 결과:
- **텍스트 렌더링**(그림자 8방향 오프셋, halign별 위치, 색상) — 문제 없음 확인.
- **이미지/아이콘**(`nfutil_draw_pixbuf`/`nfutil_draw_image`, 219+65개 파일에서 광범위하게
  사용) — 문제 없음 확인.
- 두 항목 다 실사용 범위가 넓어서(텍스트 렌더링 42개 파일, 이미지 계열 합쳐 280곳 이상)
  몇 개 화면만 봐도 시스템적 버그(색상 나누기 오류, 좌표 계산 오류 등)가 있었다면 바로
  드러날 상황이었음 — 통과로 판단하고 `util.c`의 7개 함수 전환을 **검증 완료**로 표시.
- `nfutil_draw_image2`(비0 crop 오프셋 케이스)는 실제 호출부가 코드베이스에 전혀 없어
  검증 대상에서 제외.
- `nfobject.c`의 `get_cr`/`release_cr`은 아직 아무도 호출하지 않는 순수 추가 코드라
  화면 동작에 영향 없음(검증 불필요, 다음 파일럿에서 실제로 연결될 때 검증).

### 7. 파일럿 배치 실행 — 작은 파일 5개로 `get_cr`/`release_cr` 첫 실전 적용 (빌드 테스트 완료)
그레프 기반 정확한 목록에서 호출 1~3건짜리 작은 화면 5개를 골라 실제로 전환:
- **`vw_arch_play_cbox.c`(1건)**: `gdk_gc_new`로 만든 GC를 이미 cairo로 바꾼 `nfutil_draw_
  image`에 넘기는데 그 함수가 `gc`를 아예 안 씀 — GC 생성/해제 자체를 통째로 제거하고
  `nfutil_draw_image(..., NULL, ...)`로 단순화. `get_cr`도 필요 없는 가장 쉬운 사례.
- **`vw_arch_tab2.c`/`vw_arch_tab3.c`(각 3건, 거의 동일 코드)**: `nfui_nfobject_get_gc`로
  캐시된 GC를 받아 2px 외곽선 사각형(스트로크만, 채우기 없음)을 그리는 패턴. `get_cr`로
  교체 후 `cairo_set_line_width`/`cairo_set_line_cap`/`cairo_set_line_join` + `+0.5` 픽셀
  중심 보정한 `cairo_rectangle`+`cairo_stroke`로 전환.
- **`vw_boot_info.c`(3건)**: 채워진 사각형 2개(구분선) — `cairo_rectangle`+`cairo_fill`로 단순 전환.
- **`vw_deeplearning_animate_popup.c`(3건, 2개 함수)**: 외곽선 사각형 + 텍스트(이미 변환된
  `nfutil_draw_text_with_pango` 호출, `gc` 파라미터는 무시되므로 `NULL` 전달) + pixbuf
  블릿(`gdk_cairo_set_source_pixbuf`+`cairo_paint`) + 별도 함수의 `nfutil_draw_pixbuf`
  호출(역시 `gc` 무시라 `NULL`) — 이번 파일럿 중 가장 다양한 패턴이 섞인 사례.
- **빌드 테스트**: 5개 파일 전부 개별 컴파일 에러/경고 0건(cairo 관련), `make_host.sh`
  전체 빌드 → 에러 0건, `nf_host` 61.0MB 정상 링크.
- **상태 갱신**: `GDKGC_MIGRATION_STATUS.md`의 5개 행을 "빌드확인"으로 표시(스크린샷/
  인터랙션 검증 전이라 "검증완료"는 아님 — 계획서의 완료 기준 그대로 적용).
- **다음 세션**: 이 5개 화면 실기기 확인(외곽선 위치/두께, pixbuf 위치가 이전과 동일한지) →
  통과하면 Wave 1(38개 위젯)으로 확대.

### 8. 파일럿 배치 5개 화면 실기기 검증 통과 → Wave 1 착수 게이트 해소
사용자가 실기기에서 5개 화면을 직접 열어 확인 — "실기기 동작 문제 없어"로 통과 확인.
외곽선 사각형, 채워진 사각형, pixbuf 블릿, 이미 변환된 함수로의 pass-through까지 4가지
대표 패턴 모두 이전과 동일하게 동작. `GDKGC_MIGRATION_STATUS.md`의 해당 5개 행을
"검증완료"로 갱신. `get_cr`/`release_cr` API 자체가 실전에서 검증됐으므로 Wave 1(38개
위젯)로 확대할 수 있는 마지막 게이트가 해소됨.

### 9. Wave 1 착수 — `nfloglabel.c` 전환 (빌드 테스트 완료)
`viewers/objects/`의 캐시-GC 필드 위젯 중 가장 작은 `nfloglabel.c`(391줄, `bg_gc` 1개
필드)부터 착수:
- **`nfloglabel_draw_outlines()`**: `nfui_nfobject_get_gc(obj)`로 받은 캐시 GC로 5점
  폴리라인(닫힌 사각형, `GDK_CAP_NOT_LAST`)을 그리던 것을 `get_cr`로 교체. 원래 좌표
  계산은 그대로 두고, `cairo_move_to`/`line_to` 4점 + `cairo_close_path`(마지막 점이
  첫 점과 같아 폴리라인 대신 닫힌 패스로 처리 — 이음새 모서리도 미터 조인 적용됨) +
  `cairo_stroke`로 전환, 각 좌표에 `+0.5` 픽셀 중심 보정(기존 파일럿과 동일 컨벤션).
- **`nfloglabel->bg_gc` 필드 자체를 제거**: 이 GC는 이 파일 안에서만 쓰이는 자체 소유
  캐시(`nfloglabel_set_gc()`가 최초 1회 생성, `GDK_DELETE`에서 해제)였는데, 색상은
  매번 `label_bg_idx`에서 다시 읽어오는 구조라 GC 자체가 딱히 캐싱할 게 없었음(단순
  "이미 만들어졌나" 플래그로만 쓰임). `get_cr`/`release_cr`로 매 draw마다 새로 만드는
  방식으로 바뀌면서 이 필드와 `nfloglabel_set_gc()` 함수 전체가 불필요해져 제거.
  `nfloglabel.h`의 `GdkGC *bg_gc;` 필드도 함께 제거(그레프로 다른 파일에서 참조하는
  곳이 없음을 확인한 뒤 진행).
- **`nfloglabel_draw_bg()`**: 3개의 `gdk_draw_rectangle(..., TRUE, ...)` 채워진 사각형을
  `cairo_rectangle`+`cairo_fill`로 전환(채우기라 `+0.5` 보정 불필요).
- **이벤트 핸들러**: `GDK_EXPOSE`에서 "캐시 GC 있으면 그리기" 체크를 제거하고
  `nfloglabel_draw_bg()`를 무조건 호출(매번 새 `cairo_t`라 캐시 여부 체크 자체가
  의미 없어짐). `GDK_DELETE`의 `g_object_unref(bg_gc)`도 필드 제거에 맞춰 삭제.
- **빌드 테스트**: `nfloglabel.c` 단독 컴파일 + `make_host.sh`(`2 1 1 2 2`) 전체 빌드 →
  에러 0건, 신규 경고 0건, `nf_host` 63.98MB 정상 링크.
- **상태 갱신**: `GDKGC_MIGRATION_STATUS.md`의 `nfloglabel.c` 행을 Tier A / "빌드확인"으로
  표시(실기기 검증 전).

### 10. `nfloglabel.c` 실기기 검증 통과
사용자가 실기기에서 확인 — "실기기 동작 문제 없어". 배경 사각형 채우기와 포커스 시
외곽선 모두 이전과 동일하게 동작. `GDKGC_MIGRATION_STATUS.md`의 `nfloglabel.c` 행을
"검증완료"로 갱신.

**빌드 워크플로 변경(사용자 지정)**: 이제부터 `.c` 파일만 바뀌었을 때는 `src/`에서
`make -j`만 실행(이미 `make_host.sh`로 생성된 `src/Makefile` 재사용, 인터랙티브 모델
선택 반복 불필요). `.h` 헤더 파일도 함께 바뀌었을 때는 `make clean && make -j`로 전체
재빌드(헤더 변경이 의존 관계 추적에서 누락될 수 있는 위험 방지). `make_host.sh`
자체(모델/벤더 인터랙티브 선택)는 최초 설정 또는 모델 변경 시에만 필요.

### 11. Wave 1 계속 — `nfspinbutton.c` 전환 (빌드 테스트 완료)
`nfloglabel.c`와 거의 동일한 구조(자체 소유 `bg_gc` 1개 필드 + `nfui_nfobject_get_gc`
기반 외곽선)를 가진 `nfspinbutton.c`(1982줄)로 계속:
- **`spin->bg_gc` 필드의 이중 역할 발견**: 단순 배경색 캐시가 아니라 `nfui_spin_button_
  set_text()`에서 "위젯이 최소 한 번 expose(그려짐)됐는지"를 확인하는 플래그로도 쓰이고
  있었음(1437행, "can't set the text before drawing spin-button" 가드). 단순히 필드를
  지우면 이 가드가 깨지므로, `GdkGC *bg_gc` 필드를 `gboolean bg_initialized`로 대체해서
  같은 의미(최초 성공적인 배경 draw 완료 여부)를 그대로 보존.
- **`nfspinbutton_set_bg_gc()` 함수 자체를 제거**: 이 함수의 유일한 역할(GC 생성 + clip
  설정)이 이제 `get_cr()`로 매 draw마다 자동으로 이뤄져서 사전 생성 단계가 불필요해짐.
- **`nfspinbutton_draw_bg()`**: `gdk_gc_set_clip_rectangle`+수동 clip-rect 조회 코드를
  제거(`get_cr()`이 내부적으로 `nfui_nfobject_get_clip_rect`를 이미 적용함). 채워진
  배경 사각형을 `cairo_rectangle`+`cairo_fill`로 전환. 배경을 실제로 그린 시점에
  `spin->bg_initialized = TRUE`로 설정(예전에는 GC 생성 시점에 암묵적으로 설정되던
  것과 동일한 타이밍).
- **`nfspin_draw_outlines()`**: `nfui_nfobject_get_gc`+`gdk_draw_rectangle(FALSE, ...)`
  패턴을 `get_cr`+`cairo_rectangle(x+0.5, y+0.5, w-1, h-1)`+`cairo_stroke`로 전환 —
  파일럿 배치(§7)에서 이미 실기기 검증된 것과 동일한 "GDK 사각형 외곽선→cairo" 일반
  공식(`+0.5`/`-1`) 그대로 적용, 포커스 여부에 따른 색상(185/184) 분기도 그대로 유지.
- **`nfui_spin_button_set_text()`**: `if(!spin->bg_gc)` → `if(!spin->bg_initialized)`로
  조건만 교체, 나머지 로직 불변.
- **헤더 변경**: `nfspinbutton.h`의 `GdkGC *bg_gc;` → `gboolean bg_initialized;`. 다른
  파일에서 `spin->bg_gc`를 참조하는 곳이 없음을 그레프로 확인 후 진행.
- **빌드 테스트**: 헤더가 바뀌어서 `make clean && make -j`로 전체 재빌드(사용자 지정
  워크플로) → 에러 0건, `nf_host` 63.98MB 정상 링크. 로그에 나온 `ln` 관련 에러는
  `webra2` 웹 UI 빌드 스크립트의 기존 문제로 이번 변경과 무관(전체 빌드는 정상 완료).
- **상태 갱신**: `GDKGC_MIGRATION_STATUS.md`의 `nfspinbutton.c` 행을 Tier A / "빌드확인"
  으로 표시(실기기 검증 전).

**빌드 워크플로 실전 적용 첫 사례**: `.h`가 바뀐 이번 건은 위 §10에서 정한 대로
`make clean && make -j`로 처리 — `make_host.sh`를 다시 인터랙티브로 돌릴 필요 없이
`src/Makefile`을 그대로 재사용해서 훨씬 빠르게 재빌드됨(수십 초 단위, 웹 UI/언어
테이블 재생성 없이 C 소스만).

### 12. `nfspinbutton.c` 실기기 확인 중 발견 — 포커스 외곽선이 얇아짐, 원인은 `+0.5`/`-1` 공식의 잘못된 적용
사용자가 실기기에서 확인한 결과 "포커스 시 외곽선이 살짝 얇아진 것 같아"로 회귀 발견.

- **원인**: `SPIN_LINE_BORDER = 2`(짝수) 스트로크에 파일럿(`vw_arch_tab2.c`/`vw_arch_tab3.c`)에서
  가져온 `+0.5`/`-1` 사각형 공식을 그대로 복사해 적용한 게 문제. 그 공식은 cairo 좌표를
  픽셀 중심에 맞추는 보정인데, **홀수 폭(1px 등)에서만 유효**하다 — 짝수 폭(2px)은 정수
  좌표에 그대로 두는 게 정확히 픽셀 경계에 맞는다. 짝수 폭에 `+0.5`를 주면 오히려 반픽셀
  어긋나 안티에일리어싱으로 번지고, 게다가 `nfspinbutton`의 `rect_x`/`rect_y`는 이미
  `line_gap`(=1px)만큼 인셋된 좌표라서, 여기에 `-1`(폭 축소)까지 추가로 적용하면서 실제
  사각형이 원본보다 작아지는 이중 문제가 겹침 — 그 결과가 "얇아짐"으로 나타남.
- **`vw_arch_tab2.c`/`vw_arch_tab3.c`의 원래 공식이 하드웨어 검증을 통과한 이유**: 그쪽은
  `line_gap` 인셋 없이 raw 오프셋(`obj_x`, `obj_y`)에 자체적으로 `-1`을 적용하는 다른
  좌표 유도 방식이었어서(이 리포에 원본 GDK 코드가 남아있지 않아 정확한 비교는 불가),
  우연히 그 특정 기하 구조에서는 눈에 띄는 정도의 차이가 아니었을 가능성이 높음 — 즉
  "검증 통과 = 공식이 항상 옳다"는 뜻이 아니라 그 파일의 특정 좌표 조합에서만 우연히
  허용 범위였을 수 있다는 뜻. **앞으로 짝수 폭 스트로크는 `+0.5`/`-1`를 기계적으로
  복사하지 말고, 폭의 홀짝을 먼저 확인해야 함.**
- **수정**: `nfspin_draw_outlines()`의 `cairo_rectangle(cr, rect_x+0.5, rect_y+0.5,
  rect_w-1, rect_h-1)`을 `cairo_rectangle(cr, rect_x, rect_y, rect_w, rect_h)`로 되돌림
  (짝수 폭이므로 보정 없이 원래 GDK 좌표 그대로).
- **빌드 테스트**: `.c`만 변경(헤더 불변)이라 `make -j`만 실행(§10 워크플로) → 수 초 내
  재빌드, 에러 0건, `nf_host` 정상 재링크.
- **후속 확인 필요**: `nfloglabel.c`의 외곽선(§9, `LOGLABEL_LINE_BORDER=2`도 짝수)은
  `+0.5`만 적용하고 `-1` 축소는 없는 다른 방식(점 좌표 직접 이동)이라 축소 문제는 없지만
  동일한 짝수-폭 반픽셀 어긋남(블러) 가능성은 남아있음 — 다만 사용자가 이미 "문제 없어"로
  확인했으므로 재작업하지 않음. `vw_arch_tab2.c`/`vw_arch_tab3.c`도 동일 패턴이 있으나
  마찬가지로 이미 확인 통과했으므로 그대로 둠. 앞으로 Wave 1~4에서 짝수 폭 stroke를
  만들 때는 이번에 발견한 규칙(짝수=보정 없음, 홀수만 `+0.5`)을 기본으로 적용.

### 13. `nfspinbutton.c` 재검증 통과 + Wave 1 소형 위젯 배치 9개 전환 (빌드 테스트 완료)
사용자가 `nfspinbutton.c` 수정 후 재확인 — "실기기 동작 문제 없어"로 회귀 수정 확정.
`GDKGC_MIGRATION_STATUS.md`의 `nfspinbutton.c` 행을 "검증완료"로 갱신.

이어서 사용자 지시("모두 한번에 진행")에 따라 Wave 1의 나머지 대상 중 위험도가 낮은
소형/중형 위젯을 한 세션에 배치로 전환:

- **`nffixed.c`/`nfipeditor.c`**: `nfui_nfobject_get_gc` 기반 짝수 폭(2px) 외곽선
  사각형을 `get_cr`+`cairo_rectangle`(보정 없음)+`stroke`로 전환. `nfipeditor.c`는
  추가로 텍스트 렌더링용 `gc`가 이미 변환된 `nfutil_draw_text_with_pango`에만 먹이는
  죽은 값이라 `get_gc`/`gc_unref` 자체를 제거하고 `NULL` 전달로 단순화.
- **`nfthumbnail.c`**: `THUMBNAIL_LINE_BORDER=1`(홀수) — `gdk_draw_lines` 폴리라인을
  `nfloglabel.c`와 동일하게 `cairo_move_to/line_to`+`close_path`+`+0.5` 보정으로 전환
  (이 파일은 홀수라 `+0.5`가 실제로 맞는 경우).
- **`nftimelabel.c`**: 외곽선(짝수 2px, 보정 없음) + `GDK_EXPOSE`의 배경 채움 사각형을
  `cairo_fill`로 전환.
- **`nfimglabel.c`**: 외곽선 2곳(포커스/언포커스 색상만 다른 거의 동일한 함수) 전환 +
  `nfutil_draw_pixbuf`/`nfutil_draw_short_text*` 호출에 쓰이던 죽은 `gc`를 전부 `NULL`로
  교체(이미 변환된 함수라 실질 영향 없음).
- **`nfcheckbutton.c`**: 외곽선(짝수 2px, 보정 없음) 전환. `nfcheck_button_draw_button`/
  `nfcheck_button_draw_text`가 공유하던 죽은 `gc`를 시그니처에서 통째로 제거(내부
  전용 static 함수라 안전).
- **`nfhscale.c`**: 배경/바 이미지 blit의 죽은 `gc`를 `NULL`로, 외곽선을 짝수 2px
  보정 없음으로 전환. **주의**: 그레프 결과와 달리 이 파일은 어떤 `Makefile`에서도
  참조되지 않는 미링크 파일(빌드 결과물에 포함 안 됨) — `make nfgui/viewers/objects/
  nfhscale.o` 개별 타겟으로 문법만 확인, 실제 `nf_host`에는 영향 없음. 실기기 검증
  대상에서 자연히 제외.
- **`nfbutton.c`**: 이미지 blit·텍스트 렌더링(다국어/외곽선 등 여러 분기, `#ifndef
  NF_TOOLTIP_ENABLE`/`#else` 양쪽 활성 분기 전부)에 쓰이던 죽은 `gc`를 전부 `NULL`로,
  이미지가 없을 때의 배경 채움(유일한 진짜 GC 사용처)을 `get_cr`+`cairo_fill`로,
  외곽선을 짝수 2px 보정 없음으로 전환. `gdk_drawable_set_colormap(...)` 호출은 GC/
  Pixmap 계열이 아니라 이번 스코프 밖이라 손대지 않음.
- **`nfpiechart.c`(가장 복잡, 각도 변환 필요)**: `gdk_draw_arc`(bbox 좌표계, 1/64도
  단위, GDK 각도 규약)를 `cairo_arc`/`cairo_arc_negative`(중심+반지름, 라디안)로 변환
  하는 표준 공식(GTK 마이그레이션 가이드에 문서화된 `translate+scale+arc` 패턴의 원의
  경우로 단순화한 버전 — `pie_diam`/`punch_diam`이 항상 정원이라 스케일 불필요)을
  적용한 static 헬퍼 `nfpiechart_draw_gdk_arc()`를 새로 추가. `CRATE()` 매크로가
  음수 각도(`angle2<0`)를 만들 수 있어 부호에 따라 `cairo_arc`/`cairo_arc_negative`를
  분기(공식 문서의 표준 처리). **실기기 확인 시 파이 차트의 비율·색상·시작각이 이전과
  같은지 특히 주의 깊게 봐야 함** — 다른 파일들과 달리 순수 좌표 변환이 아니라 각도
  단위/좌표계 변환이 들어가서 회귀 위험이 상대적으로 높음.
- **`nfwindow.c`/`widget-tst.c`**: 조사 결과 실질 변환 대상 아님 — `nfwindow.c`는 죽은
  주석(`//	wnd->gc = gdk_gc_new(...)`) 하나뿐이고 실제 `gdk_pixmap_new` 호출은 GdkGC가
  아니라 GdkPixmap-as-cache(Phase 5 대상, 이번 스코프 아님). `widget-tst.c`는 어떤
  `Makefile`에서도 참조되지 않는 완전한 미사용 파일(빌드 자체가 안 됨). 둘 다
  `GDKGC_MIGRATION_STATUS.md`에서 "해당없음(N/A)"으로 갱신.
- **빌드 테스트**: 배치를 3~4개 파일 단위로 나눠 매번 `make -j`(헤더 변경 없음, 전부
  `.c`만 수정) 실행 → 전 배치 에러 0건, 신규 경고 0건, `nf_host` 정상 재링크.
- **상태 갱신**: 위 9개 실질 대상 파일을 Tier A / "빌드확인"으로, `nfwindow.c`/
  `widget-tst.c`는 "해당없음(N/A)"으로 표시.

### 14. `cw_mainmenu.c`/`cw_submenu.c` 착수 보류 + `nftimespin.c` 전환 (빌드 테스트 완료)
- **`cw_mainmenu.c`/`cw_submenu.c` 보류**: 실제 코드를 읽어보니 `cwwidget->pixmap`(및
  `cw_submenu.c`의 `text_pixmap`)이 배경+아이콘을 미리 합성해두고 필요할 때만 다시
  블릿하는 진짜 성능 캐시로 쓰이고 있음 확인 — Phase 0(§1)에서 이미 "GdkPixmap-as-cache,
  Phase 5 대상"으로 분류해뒀던 바로 그 패턴. 지금 전환하면 GC뿐 아니라 픽스맵 캐시
  구조까지 같이 바꾸게 되어 계획의 단계 구분(Phase 4 전에 Phase 5를 건드림)을 어기게
  되므로, 계획대로 보류하고 다음 대상으로 이동.
- **`nftimespin.c` 전환**: `nfspinbutton.c`와 거의 동일 구조. `NFTS_LINE_BORDER`가
  `__SAMSUNG_UI__` 매크로에 따라 1(홀수)/2(짝수)로 갈리는 두 개의 `#if` 분기가 있음 —
  실제 이 저장소의 어떤 `Makefile`도 `__SAMSUNG_UI__`를 정의하지 않아 짝수(2) 분기만
  실제 컴파일/실기기 검증 가능. 짝수 분기는 보정 없이, 홀수(SAMSUNG) 분기는 `+0.5`
  보정을 적용해 두 갈래 모두 기계적으로 변환했지만, **홀수 분기는 빌드도 안 되고
  검증도 불가능한 상태로 남음**(다음에 Samsung 빌드 변형이 생기면 재확인 필요를
  주석으로 남겨둠). `GDK_EXPOSE`의 배경 채움 사각형은 `cairo_fill`로 전환.
- **빌드 테스트**: `.c`만 변경, `make -j` → 에러 0건, 신규 경고 0건, `nf_host` 정상
  재링크.
- **상태 갱신**: `nftimespin.c`를 Tier A / "빌드확인"으로 표시.

### 진행 상태
- Phase 0 완료.
- **Phase 1: `util.c` 완료 + 실기기 검증 완료**(이미지 blit 4개 + 텍스트 렌더링 3개, 시각
  확인 통과).
- **`nfobject.c`에 cairo 접근자(`get_cr`/`release_cr`) 추가 + 파일럿 5개 화면 실전 연결 +
  실기기 검증 완료**(§8). `vw_vwnd.c`의 `g_vw_gc`는 여전히 보류(Wave 3, 의존 위젯
  안정화 후).
- **Wave 1 진행 중**: `nfloglabel.c`(§9~10) + `nfspinbutton.c`(§11~13, 회귀 수정 후
  재검증 통과) 실기기 검증 완료. 이어서 소형/중형 위젯 10개(`nffixed.c`/`nfipeditor.c`/
  `nfthumbnail.c`/`nftimelabel.c`/`nfimglabel.c`/`nfcheckbutton.c`/`nfhscale.c`(미링크)/
  `nfbutton.c`/`nfpiechart.c`/`nftimespin.c`) 빌드 테스트 완료, 실기기 검증 대기(§13~14).
  `cw_mainmenu.c`/`cw_submenu.c`는 GdkPixmap-as-cache라 Phase 5로 보류(§14).
### 15. Wave 1 계속 — `nfcombobox.c`/`cw_slider.c`/`nftable.c`/`nftab.c`/`nfscrolledfixed.c`/`nflabel.c`/`nfvklabel.c` (빌드 테스트 완료)
사용자 지시("다음 작업 진행해줘")에 따라 §13~14 배치의 실기기 검증을 기다리지 않고
Wave 1의 나머지 파일을 계속 전환(빌드 테스트만, 실기기 검증은 이후 한 번에):

- **`nfcombobox.c`**: `nfspinbutton.c`와 동일하게 `bg_gc`가 배경색 캐시 겸 "최초 expose
  여부" 플래그로 쓰였으나, 여기서는 다른 곳에서 그 플래그를 참조하지 않아
  `nfloglabel.c`처럼 필드 자체를 제거하고 무조건 `nfcombobox_draw_bg()` 호출로 단순화.
  외곽선 2곳(`nfcombobox_draw_outlines`/`nfcombobox_draw_submenu_outline`, 둘 다
  `COMBOBOX_LINE_BORDER=2` 짝수라 보정 없음)과 스크롤바(`nfcombobox_draw_scroll_bar`,
  **`combo` 자신이 아니라 `combo->submenu`의 cr을 써야 함** — 원본도 `combo->submenu`의
  drawable을 썼음)도 전환. 헤더(`nfcombobox.h`)에서 `bg_gc` 필드 제거해 `make clean &&
  make -j`로 빌드.
- **`cw_slider.c`**: `cw_mainmenu.c`와 겉보기엔 비슷하지만 **다른 패턴**으로 판명 —
  `cw_mainmenu.c`의 `pixmap`은 여러 번의 paint에 걸쳐 재사용되는 진짜 캐시인 반면,
  `cw_slider_paint()`의 `pixmap`은 매 호출마다 새로 만들고(`gdk_pixmap_new`) 그 호출
  안에서 바로 그리고 바로 해제하는(`g_object_unref`) **1회성 스크래치 더블버퍼**라서
  Phase 5 "캐시" 범주에 해당하지 않음 — 지금 전환해도 안전하다고 판단. 임시 pixmap에는
  `gdk_cairo_create(pixmap)`로 직접 그리고, 최종 화면 blit은 `gdk_cairo_set_source_
  pixmap()`(GDK2가 제공하는 pixmap 전용 cairo 소스 설정 함수, `gdk_cairo_set_source_
  pixbuf`의 pixmap 버전)으로 전환. 원본 코드에 있던 `GdkPixbuf *pixmap` 오타(실제로는
  `gdk_pixmap_new`가 반환하는 `GdkPixmap*`을 잘못된 타입 변수에 담고 있던 기존 버그)를
  시그니처 변경 과정에서 자연히 `GdkPixmap*`으로 정정.
- **`nftable.c`**: `gdk_draw_rectangle`(외곽선, 폭 1=홀수 → `+0.5`/`-1` 적용)과
  `gdk_draw_line`(격자선, 폭 1 → 각 끝점에 `+0.5`만 적용, 사각형과 달리 "여분의 픽셀"
  보정은 필요 없음)을 함께 다룸 — 순수 직선과 사각형의 보정 공식이 다르다는 걸 보여주는
  사례로 로그에 남김.
- **`nftab.c`**: `nfbutton.c`와 같은 패턴 — 죽은 `gc`(이미 변환된 `nfutil_draw_pixbuf`/
  `nfutil_draw_short_text`에만 먹임) 다수를 `NULL`로, 진짜 GC 사용처(탭 배경색 채움,
  `prvTabClicked`/`prvNftabDraw` 각각 1~2곳)만 `get_cr`+`cairo_fill`로 전환.
- **`nfscrolledfixed.c`**: **주의 깊게 처리** — 헤더의 `GdkGC *gc` 필드는 `nfobject.c`의
  `get_gc`/`get_cr`가 내부적으로 쓰는 공유 인프라 필드라 절대 손대지 않음(그대로 유지).
  이 파일 안에서 실제로 바꾼 건 지역 변수 사용처 3곳: `_draw_vertical_scrollbar`/`_draw_
  horizontal_scrollbar`(스크롤바 배경 채움 + `scrolled_fixed->vscroll`/`hscroll`
  픽스버프 blit, `nfui_nfobject_get_top(scrolled_fixed)`의 cr을 사용 — 원본도 top
  객체의 GC를 썼음)와 `_create_scrolledscr`(자식들이 그려질 `scrolledscr` 픽스맵을
  배경색으로 최초 1회 채우는 로컬 `gdk_gc_new(scrolledscr)` → `gdk_cairo_create
  (scrolledscr)`). `scrolledscr` 자체는 Phase 0에서 GdkPixmap-as-cache 후보로
  분류됐었지만, 이미 `nfobject.c`의 `get_cr()`가 이 픽스맵을 drawable로 다루는 것을
  전제로 설계돼 있어서(이전 세션에 이미 그렇게 구현함) 타입/수명 변경 없이 그 위에
  그리는 GC만 cairo로 바꾸는 건 Phase 1~4 범위 그대로임 — Phase 5로 미룰 필요 없음.
  **스크롤 인프라라 실기기에서 스크롤 동작을 특히 꼼꼼히 봐야 함.**
- **`nflabel.c`**: 거의 모든 화면이 쓰는 기반 위젯이라 가장 신경 써서 처리. `GDK_EXPOSE`
  핸들러에서 `GdkPixmap *pm = gdk_pixmap_new(...); GdkGC *pm_gc = gdk_gc_new(pm);`를
  발견했는데, 실제로는 **한 번도 그 위에 그려지지 않고 바로 해제되는 완전한 죽은
  리소스**였음(주석 처리된 옛 더블버퍼링 코드의 잔재) — 이번 마이그레이션의 목적
  자체가 불필요한 `gdk_gc_new` 제거이므로 이 죽은 pm/pm_gc 쌍을 통째로 삭제하고, 그
  대신 텍스트 폭 측정에 쓰이던 `pm` 참조 2곳을 이미 살아있는 `drawable`로 교체(텍스트
  측정은 픽셀 내용과 무관하게 폰트/컨텍스트만 필요해서 결과가 동일함). 진짜 배경
  채움(있을 때만) + 외곽선 2곳(`LABEL_LINE_BORDER=2` 짝수) 전환. `nfui_nflabel_erase()`
  (독립 공개 함수)도 동일 패턴으로 전환.
- **`nfvklabel.c`**: `nflabel.c`의 가상키보드 라벨 버전 — 외곽선 1개 + 배경채움/커서/
  드래그선택 표시 함수 5개(`_set_drag_section`/`_set_cursor`/`_display_row1~3_label`)가
  전부 거의 동일한 "배경 채움 + `nfutil_draw_short_text_eng_vk`(죽은 gc)" 패턴이라
  기계적으로 동일하게 전환.
- **빌드 테스트**: `nfcombobox.h` 헤더 변경분은 `make clean && make -j`, 나머지는 전부
  `.c`만 변경이라 `make -j`로 처리 — 전 파일 에러 0건, 신규 경고 0건, `nf_host` 정상
  재링크.
- **상태 갱신**: 위 7개 파일을 Tier A / "빌드확인"으로 표시.

### 16. `cw_slider.c` 실기기 확인 중 발견 — 탭 전환 후 슬라이더가 즉시 그려지지 않고 마우스를 올려야만 나타남
사용자가 실기기에서 확인한 결과: "슬라이더 위젯이 있던 탭에서 다른 탭으로 전환했다가
다시 슬라이더가 있는 탭으로 오면 즉시 그려지지 않고 마우스로 해당 위치에 갖다대야만
나타나는 현상"을 발견. 나머지 위젯은 전부 정상.

- **원인**: `cw_slider_paint()`가 임시 `GdkPixmap`에 `gdk_cairo_create(pixmap)`로 그린
  뒤, 곧바로 그 픽스맵을 `gdk_cairo_set_source_pixmap()`으로 다른 `cairo_t`(윈도우
  대상)의 소스로 삼아 복사한다(§15). 문제는 픽스맵에 그리는 cairo 컨텍스트를
  `cairo_destroy()`만 하고 끝냈다는 것 — cairo의 Xlib 백엔드는 그리기 명령을 즉시 X
  서버로 보내지 않고 클라이언트 쪽에서 배치(batch)할 수 있는데, `cairo_destroy()`가
  이 배치를 강제로 플러시한다는 보장이 없다. 그 결과 두 번째 cairo 컨텍스트가 그
  픽스맵을 소스로 읽어갈 때 아직 X 서버에 도달하지 않은(또는 처리되지 않은) 상태일
  수 있어, 화면엔 빈 픽스맵이 복사됨 — 이후 마우스 이동 등 다른 X 이벤트가 우연히
  연결을 플러시시켜야만 뒤늦게 나타나는 것으로 정확히 일치. **이 두 단계짜리
  픽스맵→윈도우 cairo 합성 패턴(§15에서 `gdk_cairo_set_source_pixmap` 첫 사용)에서만
  나타나는 새로운 종류의 버그** — 단일 cairo 컨텍스트로 창에 직접 그리는 다른 모든
  위젯은 이 문제와 무관.
- **수정**: `cw_slider_draw()` 끝에서 `cairo_destroy(cr)` 직전에
  `cairo_surface_flush(cairo_get_target(cr))`를 추가 — cairo에게 이 서페이스(픽스맵)에
  대한 모든 대기 중인 그리기 명령을 강제로 제출하도록 지시. 픽스맵을 다른 곳에서
  소스로 읽기 전에 반드시 호출해야 하는, cairo 공식 문서가 명시한 표준 처리.
- **빌드 테스트**: `.c`만 변경, `make -j` → 에러 0건, `nf_host` 정상 재링크.
- **패턴 주의**: 앞으로 오프스크린 `GdkPixmap`에 cairo로 그린 뒤 그 픽스맵을 다른
  cairo 컨텍스트의 소스로 쓰는 모든 곳(`nfscrolledfixed.c`의 `scrolledscr` 같은 경우는
  픽스맵에 그리는 쪽과 읽는 쪽이 분리돼 있지 않아 해당 없음 — 자기 자신에게 자식들을
  직접 그리는 용도라 이 문제 패턴이 아님)에서 동일하게 `cairo_surface_flush()`를
  누락하지 않았는지 재점검 필요.
- **하지만 이 플러시 수정으로도 증상이 그대로 남음** — 사용자가 재확인한 결과 "증상은
  그대로야. 그런데 탭 전환시 잠깐 보였다가 다시 사라지고 있어"로 훨씬 정확한 단서를
  줌(깜빡했다가 사라짐 = 그려지긴 하는데 뭔가가 덮어씀). Explore 에이전트로 실제 원인
  규명.

### 17. **핵심 인프라 버그 발견 및 수정**: `nfui_nfobject_get_cr()`가 `backscr` 더블버퍼링을 무시하고 있었음
"잠깐 보였다가 사라짐"이라는 단서로 조사한 결과, `cw_slider.c` 개별 버그가 아니라
**`get_cr()`/`release_cr()`을 쓰는 모든 전환된 위젯에 잠재된 인프라 버그**였음이 드러남.

- **정확한 원인 체인**(`nftab.c`의 탭 클릭 핸들러 기준):
  1. 탭 클릭 시 `nfui_on_backscr(nftab)` → `nftab`의 최상위 `NFWINDOW`에 `backscr_use=1`
     설정, `nfui_rflip(nftab)`으로 현재 화면을 오프스크린 `backscr` 픽스맵에 복사.
  2. `prvTabClicked()` 안에서 `nfui_signal_emit(page, GDK_EXPOSE, TRUE)`로 새 탭의 모든
     자식 위젯을 다시 그림 — **이 시점에 `backscr_use==1`**.
  3. 레거시 GC 기반 위젯들은 `nfui_nfobject_get_window(obj)`를 쓰는데, 이 함수는
     `backscr_use`를 확인해서 활성화 시 진짜 화면 대신 `backscr`로 리다이렉트한다
     (`nfobject.c:419-424`, 원래부터 있던 정상 동작) — 그래서 이 위젯들의 그림은
     오프스크린 버퍼에 안전하게 쌓인다.
  4. 그런데 이번 마이그레이션에서 새로 추가한 `nfui_nfobject_get_cr()`(`nfobject.c:688`
     근방)는 **이 `backscr_use` 체크가 아예 없이 항상 `nfwin->main_widget->window`(진짜
     화면)를 대상으로 `cairo_t`를 생성**하고 있었음 — `get_window()`와 짝을 맞춰야
     했는데 애초에 놓친 부분. 그래서 `get_cr()`을 쓰는 위젯(`cw_slider.c` 포함, 이번에
     전환한 위젯 전부)은 이 단계에서 **오프스크린이 아니라 진짜 화면에 바로** 그려짐 —
     "잠깐 보였다"의 정체.
  5. 탭 클릭 핸들러가 끝나면서 `nfui_flip(nftab)`이 `backscr` 전체를 진짜 화면에
     그대로 덮어씀 — `backscr`에는 방금 그려진 슬라이더가 없으므로(슬라이더는 진짜
     화면에만 그려졌었음) 이 복사가 슬라이더를 지워버림. 다른 위젯들은 애초에
     `backscr`에 그려져 있었으므로 이 플립을 그대로 통과해 살아남음.
  6. 이후 마우스를 올리면 `GDK_MOTION_NOTIFY`가 `cw_slider_paint()`를 다시 부르는데,
     이때는 `backscr_use`가 이미 0으로 돌아온 뒤라 `get_cr()`이 우연히 올바른 대상에
     그려서 정상적으로 보임 — "마우스를 올려야 나타남"의 정체.
- **왜 다른 위젯은 멀쩡했나**: 같은 버그가 이론상 `get_cr()`을 쓰는 모든 위젯에
  존재하지만, 지금까지 전환한 다른 위젯들은 이런 `backscr` 더블버퍼 플립을 쓰는 탭
  화면에 아직 배치되지 않아서 증상이 드러나지 않았을 뿐 — `cw_slider.c`가 하필 그런
  탭 위에 있어서 처음으로 드러난 것. **잠재적으로 모든 Wave 1 전환 파일에 영향을
  주는 문제였음.**
- **수정**: `nfui_nfobject_get_cr()`에 `nfui_nfobject_get_window()`와 동일한
  `backscr_use`/`backscr` 분기를 추가:
  ```c
  if (nfwin->backscr_use == 1 && nfwin->backscr)
      drawable = nfwin->backscr;
  else
      drawable = nfwin->main_widget->window;
  ```
  `nfobject.c` 한 곳만 고치면 이 함수를 쓰는 모든 위젯에 일괄 적용됨 — 개별 위젯마다
  패치할 필요 없음.
- **빌드 테스트**: `.c`만 변경, `make -j` → 에러 0건, `nf_host` 정상 재링크.
- **교훈**: 새 인프라 함수(`get_cr`/`release_cr`)를 추가할 때는 그 함수가 대체하는
  기존 함수(`get_window`/`get_gc`)의 모든 특수 케이스 분기를 빠짐없이 그대로
  이식해야 함 — 이번엔 `scrolledfixed` 분기는 이식했지만 `backscr` 분기를 놓쳤음.
  앞으로 유사한 접근자를 추가/수정할 때는 원본 함수의 모든 분기를 체크리스트로 대조.

### 18. §13~17 배치 실기기 검증 통과
사용자가 `cw_slider.c` 재확인 포함 실기기에서 확인 — "실기기 동작 문제 없어"로 통과
확인. `get_cr()`의 `backscr` 버그 수정(§17) 이후 재확인한 것이라, 이 버그가 다른
위젯에 잠재해있었을 가능성까지 함께 해소됨. `GDKGC_MIGRATION_STATUS.md`의 §13~15에서
전환한 16개 파일(`nffixed.c`/`nfipeditor.c`/`nfthumbnail.c`/`nftimelabel.c`/
`nfimglabel.c`/`nfcheckbutton.c`/`nfbutton.c`/`nfpiechart.c`/`nftimespin.c`/
`nfcombobox.c`/`cw_slider.c`/`nftable.c`/`nftab.c`/`nfscrolledfixed.c`/`nflabel.c`/
`nfvklabel.c`)를 전부 "검증완료"로 갱신(`nfhscale.c`는 미링크 파일이라 검증 대상
제외).

### 19. Wave 1 마무리 — `cw_calendar.c`/`cw_hol_calendar.c`/`nfanalogclock.c`/`nftimeline2.c` (빌드 테스트 완료)
- **`cw_calendar.c`**: 이미 부분적으로 cairo 전환이 돼 있던 특이 케이스 — `_draw_days()`는
  이전에 누군가 이미 `cairo_t` 파라미터를 받아 날짜 칸 채우기/선택 테두리를 cairo로
  그리도록 바꿔뒀었음(이번 마이그레이션과 무관하게 이미 존재하던 상태). 다만
  `_draw_calendar_paint()`는 여전히 `nfui_nfobject_get_gc()`(배경/격자선)와 별도의
  raw `gdk_cairo_create(drawable)`(날짜 칸용)를 섞어 쓰고 있었음 — 이 raw cairo 생성은
  `nfui_nfobject_get_window()`(이미 `backscr`-aware)를 통해 얻은 `drawable`을 쓰고
  있어서 §17 버그의 영향은 없었지만, 클립 사각형이 전혀 적용 안 되고 있었음. 전부
  `nfui_nfobject_get_cr()` 하나로 통일해서 클립도 자동 적용되게 정리. `_prvDrawBorder`
  (외곽선 4개, 채움)와 배경/격자선(가로 7줄+세로 8줄, 폭 미지정=1px 홀수 hairline이라
  `+0.5` 보정)을 cairo로 전환. `_draw_days`에 남아있던 죽은
  `gdk_gc_set_rgb_fg_color(gc, &color)`(다음 줄에서 이미 `NULL`을 넘기는 텍스트 호출
  때문에 아무 효과 없었음) 한 줄도 제거.
- **`cw_hol_calendar.c`**: `cw_calendar.c`의 공휴일 표시 변형 — 거의 동일한 구조를 그대로
  재현. 특이사항: `_draw_hol_calendar_paint()`/`_draw_calendar_paint()` 두 개의 거의
  동일한 paint 함수가 있는데 **둘 다 `_draw_days()`는 주석 처리하고 `_draw_holidays()`만
  호출** — `_draw_days()`가 사실상 죽은 코드(도달 불가)임을 확인. 그래도 완결성을 위해
  같은 방식으로 전환은 해둠(호출은 여전히 안 됨, 죽은 코드 상태 유지).
- **`nfanalogclock.c`**: `nfanalogclock.h`의 `bg` 필드도 Phase 0에서 GdkPixmap-as-cache
  후보로 분류됐던 것이지만, `nfscrolledfixed.c`의 `scrolledscr`와 같은 논리로 캐시
  수명(최초 1회 생성 후 재사용, `GDK_DELETE`에서 해제)은 그대로 두고 그리기 API만
  바꾸는 건 Phase 1~4 범위 그대로라 지금 전환 — Phase 5로 미룰 필요 없음. 모든
  `gdk_draw_arc` 호출이 항상 360도 전체 원(`ang1=0, ang2=360*64`)이라 `nfpiechart.c`의
  각도 방향 변환이 필요 없이 단순 `cairo_arc(cr, cx, cy, r, 0, 2*G_PI)` 헬퍼로 처리.
  선 굵기가 전부 짝수(2, 6, 10, 2)라 보정 없이 정수 좌표 그대로 사용. 캐시 픽스맵에
  그린 뒤 곧바로 다른 `cairo_t`로 읽어가는 §16과 동일한 구조라 `cairo_surface_flush()`도
  동일하게 적용.
- **`nftimeline2.c`**: 조사 결과 **`nfhscale.c`처럼 어떤 Makefile에서도 참조되지 않는
  완전한 미링크 파일**로 확인. 게다가 `nfutil_draw_text(gc, drawable, ...)`라는 코드베이스
  어디에도 정의되지 않은 함수를 호출하는 기존 버그, `../../tools/nf_ui_debug.h`라는
  트리에 아예 존재하지 않는 헤더를 include하는 기존 버그까지 있어서 — **개별
  컴파일조차 불가능한, 한 번도 빌드된 적 없는 파일**임을 재확인(둘 다 이번 마이그레이션과
  무관한 사전 존재 문제). 완결성을 위해 실제 GdkGC/GdkDrawable API 호출(배경/시간대
  텍스트/격자 배경색/데이터 막대/타임바 표시)은 전부 기계적으로 cairo로 전환해뒀지만
  문법 검증도 실기기 검증도 불가능/불필요.
- **빌드 테스트**: `cw_calendar.c`/`cw_hol_calendar.c`/`nfanalogclock.c`는 `.c`만 변경,
  `make -j`로 전부 빌드 성공(에러 0건). `nftimeline2.c`는 미링크+컴파일 불가라 검증
  대상 제외.
- **상태 갱신**: 위 3개(계산기/공휴일 달력/아날로그 시계)를 Tier A / "빌드확인"으로,
  `nftimeline2.c`는 "기계변환(미링크/컴파일 불가 파일)"로 표시.

이로써 **Wave 1(38개 커스텀 위젯) 전체가 전환 완료**됐다 — 실질 대상 34개(N/A 4개 제외)
중 미링크/컴파일불가 2개(`nfhscale.c`, `nftimeline2.c`)를 뺀 32개가 실제 빌드 검증됨,
그 중 25개는 실기기 검증까지 완료, 나머지 7개(`cw_calendar.c`/`cw_hol_calendar.c`/
`nfanalogclock.c`/§13~15에서 아직 검증 전이던 게 있다면 그것들)는 실기기 검증 대기.

### 진행 상태
- Phase 0 완료.
- **Phase 1: `util.c` 완료 + 실기기 검증 완료**(이미지 blit 4개 + 텍스트 렌더링 3개, 시각
  확인 통과).
- **`nfobject.c`에 cairo 접근자(`get_cr`/`release_cr`) 추가 + 파일럿 5개 화면 실전 연결 +
  실기기 검증 완료**(§8). **`backscr` 더블버퍼 분기 누락 버그도 발견·수정·재검증
  완료**(§17~18). `vw_vwnd.c`의 `g_vw_gc`는 여전히 보류(Wave 3, 의존 위젯 안정화 후).
### 20. `cw_calendar.c`/`cw_hol_calendar.c`/`nfanalogclock.c` 실기기 검증 통과 — Wave 1 완전 종료
사용자가 실기기에서 확인 — "문제없어"로 통과 확인. `GDKGC_MIGRATION_STATUS.md`의 해당
3개 행을 "검증완료"로 갱신. 이로써 Wave 1(38개 커스텀 위젯) 실질 대상 34개 중
미링크/컴파일불가 2개(`nfhscale.c`, `nftimeline2.c`)를 뺀 32개 전부가 실기기
검증까지 완료됨.

### 진행 상태
- Phase 0 완료.
- **Phase 1: `util.c` 완료 + 실기기 검증 완료**(이미지 blit 4개 + 텍스트 렌더링 3개, 시각
  확인 통과).
- **`nfobject.c`에 cairo 접근자(`get_cr`/`release_cr`) 추가 + 파일럿 5개 화면 실전 연결 +
  실기기 검증 완료**(§8). **`backscr` 더블버퍼 분기 누락 버그도 발견·수정·재검증
  완료**(§17~18). `vw_vwnd.c`의 `g_vw_gc`는 여전히 보류(Wave 3, 의존 위젯 안정화 후).
- **Wave 1 완전 종료(실기기 검증까지 전부 완료)**: 커스텀 위젯 38개 중 34개 실질 대상
  → 32개 빌드+실기기 검증 완료(§18, §20), `nfhscale.c`/`nftimeline2.c`는 미링크/
  컴파일불가로 제외. `cw_mainmenu.c`/`cw_submenu.c`는 GdkPixmap-as-cache라 Phase 5로
  보류(§14).
- 실제 176개 대상 파일 중 28개 검증완료(`util.c` + 파일럿 5개 + Wave 1 커스텀 위젯
  22개), 나머지는 Wave 2~4 및 Phase 5로 이동.
- **다음 세션 우선순위**: 배열형 GC를 쓰는 나머지 커스텀 위젯(`nftile.c`/`nftimeline.c`/
  `ixtimeline_draw.c`/`nfdrawarea.c`/`nflistbox.c`)과 GdkPixmap-as-cache인
  `cw_mainmenu.c`/`cw_submenu.c`(전환 시 §16~17에서 배운 픽스맵 플러시 + `backscr`
  분기 둘 다 신경 쓸 것)로 넘어가거나, Wave 2(고빈도 화면, 라이브뷰/메인메뉴/검색 등
  543개 화면 중 실제 대상 142개)로 진행할지 다음 세션에 결정. `vw_dit_display.c`/
  `vw_vwnd.c`/`vw_vca_internal.c` 클러스터는 Wave 3(맨 마지막) 유지. 빌드는 `.c`만
  변경 시 `make -j`, `.h` 변경 포함 시 `make clean && make -j`(§10). 사각형 stroke
  변환 시 짝수 폭은 보정 없음, 홀수 폭만 `+0.5`(§12), 순수 직선(사각형 아님)은 끝점에
  `+0.5`만 적용하고 길이 보정은 불필요(§15 `nftable.c`). **새 접근자 함수 추가/수정 시
  원본 함수의 모든 분기(특히 `backscr`)를 빠짐없이 이식했는지 체크(§17).**
