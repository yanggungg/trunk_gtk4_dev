#ifndef __NF_AUDIO_CONVERT_H__
#define __NF_AUDIO_CONVERT_H__

guchar nf_audio_cvt_lpcm16_to_muraw(short pcm_val);
short nf_audio_cvt_search_seg(short val, short *table, short size);
short nf_audio_cvt_muraw_to_lpcm16(guchar u_val);
void nf_audio_convert(guchar *stream_src, gchar *stream_dest, guint len);

/* PCM WAV 파일을 G.711 mu-law raw 파일로 변환.
 * 지원: 16bit PCM, 임의 샘플레이트, 모노/스테레오.
 * 출력: 8bit mu-law, 8000Hz, 모노, 헤더 없음.
 * src_path == dst_path 도 가능 (임시 파일 사용).
 * 반환: 0 성공, -1 실패 */
gint nf_wav_to_ulaw_file(const gchar *src_path, const gchar *dst_path);

#endif

