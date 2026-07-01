#!/bin/sh

set -e   # 중간에 에러 발생 시 즉시 종료

# 기준 경로 (필요 시 수정)
BASE_DIR="$HOME/filesys_ipxp5"
NFDVR_DIR="$BASE_DIR/NFDVR"
FWPACK_DIR="$NFDVR_DIR//tools/firmware_script/nvt_9833x"
LIST_FILE="$FWPACK_DIR/roselist.conf"

echo "=== 1. filesys svn update ==="
cd "$BASE_DIR"
svn up

echo "=== 2. filesys/NFDVR svn update ==="
cd "$NFDVR_DIR"
svn up

echo "=== 3. list.tp 5번째 항목 숫자 +1 ==="
cd "$FWPACK_DIR"

if [ ! -f "$LIST_FILE" ]; then
    echo "ERROR: roselist.conf 파일이 존재하지 않습니다."
    exit 1
fi

# 백업 생성
cp roselist.conf roselist.conf.bak

# 5번째 필드를 +1 처리
# awk:
#  - 공백 기준 필드
#  - 5번째 컬럼($5) 숫자 +1
awk '
{
    if ($5 ~ /^[0-9]+$/) {
        $5 = $5 + 1
    }
    print
}
' roselist.conf.bak > roselist.conf

echo "roselist.conf  수정 완료 (백업: roselist.conf.bak)"

echo "=== 4. fwpack.sh 실행 ==="
#chmod +x fwpack.sh
#./fwpack.sh
sh rose roselist.conf TRUNK

echo "=== FW 패키징 자동화 완료 ==="
