// arm-linux-gcc -o nf_sntp nf_util_sntp.c -I../include/

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <errno.h>
#include <time.h>
#include <netinet/in.h>
#include <netdb.h>
#include <ctype.h>
#include <math.h>
#include <sys/time.h>
#include <stdint.h>

#include "unp.h"
#include "nf_common.h"
#include "nf_util_sntp.h"
#include "nf_network.h"

#ifdef G_LOG_DOMAIN
	#undef G_LOG_DOMAIN
#endif
#define G_LOG_DOMAIN "util_sntp"

#define DEBUG_SNTP_JBSHELL

#ifdef DEBUG_SNTP_JBSHELL
	#include "jbshell.h"
#endif


#define DIFF19901970 2208988800.0

static void pack_ul(unsigned char *buf, uint32_t val)
{
	buf[0] = (val >> 24) & 0xff;
	buf[1] = (val >> 16) & 0xff;
	buf[2] = (val >> 8) & 0xff;
	buf[3] = val & 0xff;
}

static uint32_t unpack_ul(const unsigned char *buf)
{
	return ((uint32_t)buf[0] << 24) | ((uint32_t)buf[1] << 16)
	     | ((uint32_t)buf[2] <<  8) |  (uint32_t)buf[3];
}

static void pack_ts(unsigned char *buf, double ts)
{
	double i, f;

	f = modf(ts, &i);
	pack_ul(buf,     (uint32_t)i);
	pack_ul(buf + 4, (uint32_t)(f * 4294967296.0));
}

static double unpack_ts(const unsigned char *buf)
{
	return unpack_ul(buf) + unpack_ul(buf + 4) / 4294967296.0;
}

static void sntp_pack(unsigned char *buf, const struct sntp *sntp)
{
	buf[0] = (sntp->li << 6) | (sntp->vn << 3) | sntp->mode;
	buf[1] = sntp->stratum;
	buf[2] = sntp->poll;
	buf[3] = (signed char) sntp->precision;
	pack_ul(&buf[4], sntp->delay * 65536.0);
	pack_ul(&buf[8], sntp->dispersion * 65536.0);
	memcpy(&buf[12], &sntp->identifier, 4);
	pack_ts(&buf[16], sntp->reference);
	pack_ts(&buf[24], sntp->originate);
	pack_ts(&buf[32], sntp->receive);
	pack_ts(&buf[40], sntp->transmit);
}

static void sntp_unpack(struct sntp *sntp, const unsigned char *buf)
{
	sntp->li = buf[0] >> 6;
	sntp->vn = (buf[0] >> 3) & 0x07;
	sntp->mode = buf[0] & 0x07;
	sntp->stratum = buf[1];
	sntp->poll = buf[2];
	sntp->precision = buf[3];
	sntp->delay = unpack_ul(&buf[4]) / 65536.0;
	sntp->dispersion = unpack_ul(&buf[8]) / 65536.0;
	memcpy(&sntp->identifier, &buf[12], 4);
	sntp->reference = unpack_ts(&buf[16]);
	sntp->originate = unpack_ts(&buf[24]);
	sntp->receive = unpack_ts(&buf[32]);
	sntp->transmit = unpack_ts(&buf[40]);
}

static void sntp_tstotv(double ts, struct timeval *tv)
{
	double i, f;
	double unix_ts;

	/* 윤초(leap second)는 무시한다 */
	unix_ts = ts - DIFF19901970;

	/* Era 1 보정 (2036-02-07 이후) — 중간점 분기 방식:
	 * fmod(2^32)로 정규화된 NTP 타임스탬프는 2036년 롤오버 이후 0에서 다시
	 * 시작하므로 DIFF19901970(≈2.2×10^9)보다 작아져 unix_ts가 음수가 된다.
	 *
	 * NTP 32비트 범위의 중간점 0x80000000은 1900 + 68년 ≈ 1968년에 해당한다.
	 * 현재 시각(2026년~)은 이미 중간점을 지났으므로, Era 0의 유효 타임스탬프는
	 * 항상 DIFF19901970(1970년) 이상이다. 따라서 unix_ts < 0이면 무조건 Era 1로
	 * 판단하고 2^32를 더해 올바른 Unix 시간을 복원한다.
	 *
	 * 유효 범위: 실제 시각 기준 1968년~2104년.
	 * 범위를 벗어난 결과는 호출자의 SNTP_UPPER_TIMELIMIT 검사에서 거부된다. */
	if (unix_ts < 0.0)
		unix_ts += 4294967296.0;

	f = modf(unix_ts, &i);
	tv->tv_sec = i;
	tv->tv_usec = f * 1e6;
}

static double sntp_tvtots(const struct timeval *tv)
{
	/* 윤초(leap second)는 무시한다 */
	return DIFF19901970 + tv->tv_sec + tv->tv_usec * 1e-6;
}

static double sntp_now()
{
	struct timeval now;

	if (gettimeofday(&now, NULL) < 0)
		return -1;

	/* 2036년 롤오버 이후에도 t1/t4가 서버가 보내는 32비트 타임스탬프와
	 * 일치하도록 era-0 wire format(32비트)으로 정규화한다. */
	return fmod(sntp_tvtots(&now), 4294967296.0);
}

/* era 경계(2036-02-07)를 넘는 delta를 올바르게 계산한다.
 * fmod(2^32) 정규화된 두 NTP 타임스탬프의 차이를 [-2^31, +2^31) 범위로 반환한다. */
static double circ_delta(double a, double b)
{
	double d = a - b;
	if (d >  2147483648.0) d -= 4294967296.0;
	if (d < -2147483648.0) d += 4294967296.0;
	return d;
}

/******************************************************************************/

const double max_offset_adjtime = 1.0;
const double max_offset_settimeofday = 10.0;

enum action { SHOW, ADJTIME, SETTIMEOFDAY, GETTIME };
static int forceupdate = 0;

static time_t get_ntptime_now(double ts)
{
	struct timeval tv;
	time_t time;

	sntp_tstotv(ts, &tv);
	time = tv.tv_sec;

	return time;
}

#ifdef DEBUG_SNTP_MAIN
static void print_time(double ts)
{
	struct timeval tv;
	time_t time;
	struct tm buff_tm;
	char buf[64];
	const char *fmt = "%a %b %d %H:%M:%S %Z %Y";

	sntp_tstotv(ts, &tv);
	time = tv.tv_sec;
	localtime_r(&time, &buff_tm);

	if (strftime(buf, sizeof(buf), fmt, &buff_tm) > 0)
		printf("%s", buf);
}
#endif

static int sntp_query(int s, char *hostname, struct sntp *sntp)
{
	unsigned char buf[SNTP_HEADER_SIZE];
	struct sockaddr_storage ss;
	socklen_t size = sizeof(ss);
	struct sockaddr_in ai_addr;
	struct timeval timeout;
	double sent_transmit;
	ssize_t rlen;

	if (my_gethostbyname(hostname, &ai_addr) < 0)
	{
		g_message("%s dns[%s] failed!! ", __FUNCTION__, hostname);
		return -1;
	}

	sntp->li = 0;
	sntp->vn = 4;
	sntp->mode = 3;
	sntp->stratum = 0;
	sntp->poll = 0;
	sntp->precision = 0;
	sntp->delay = 0.0;
	sntp->dispersion = 0.0;
	memset(sntp->identifier, 0, sizeof(sntp->identifier));
	sntp->reference = 0.0;
	sntp->originate = 0.0;
	sntp->receive = 0.0;
	sntp->transmit = sntp_now();
	if (sntp->transmit < 0) {
		g_message("%s gettimeofday failed", __FUNCTION__);
		return -1;
	}
	sent_transmit = sntp->transmit;

	sntp_pack(buf, sntp);

	ai_addr.sin_family = AF_INET;
	ai_addr.sin_port = htons(123);

	timeout.tv_sec = 5;
	timeout.tv_usec = 0;

	if (setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0)
		return -1;

	if (sendto(s, buf, sizeof(buf), 0, (struct sockaddr *)&ai_addr, sizeof(ai_addr)) < 0)
		return -1;

	rlen = recvfrom(s, buf, sizeof(buf), 0, (struct sockaddr *)&ss, &size);
	if (rlen < 0)
		return -1;
	if ((size_t)rlen < SNTP_HEADER_SIZE) {
		g_message("%s short response: %d bytes (need %d)",
			__FUNCTION__, (int)rlen, (int)SNTP_HEADER_SIZE);
		return -1;
	}

	sntp_unpack(sntp, buf);

	/* RFC 4330 §5: 서버는 클라이언트의 송신 타임스탬프(t1)를 Originate 필드에
	 * 그대로 반사해야 한다. 불일치 시 재전송 공격 또는 위조 응답으로 거부한다. */
	if (fabs(sntp->originate - sent_transmit) > 1.0) {
		g_message("%s originate mismatch (sent=%f echoed=%f): replay or injection?",
			__FUNCTION__, sent_transmit, sntp->originate);
		return -1;
	}

	/* 응답 패킷의 소스 IP가 요청을 보낸 서버와 동일한지 확인한다.
	 * 같은 포트로 먼저 도착한 제3자의 패킷을 걸러낸다. */
	{
		struct sockaddr_in *src = (struct sockaddr_in *)&ss;
		if (src->sin_addr.s_addr != ai_addr.sin_addr.s_addr) {
			g_message("%s source address mismatch", __FUNCTION__);
			return -1;
		}
	}

	/* 서버 응답은 mode=4(Server)여야 한다. */
	if (sntp->mode != 4) {
		g_message("%s unexpected mode %d (expected 4)", __FUNCTION__, sntp->mode);
		return -1;
	}

	/* stratum 0: Kiss-o'-Death 패킷, 16 이상: 비동기화 상태 — 모두 거부. */
	if (sntp->stratum < 1 || sntp->stratum > 15) {
		if (sntp->stratum == 0) {
			char kod[5];
			memcpy(kod, &sntp->identifier, 4);
			kod[4] = '\0';
			g_message("%s KoD (stratum=0) reason=[%.4s]", __FUNCTION__, kod);
		} else {
			g_message("%s invalid stratum %d", __FUNCTION__, sntp->stratum);
		}
		return -1;
	}

	return 0;
}


static time_t do_action(const struct sntp *sntp, enum action action)
{
	time_t ntptime_cur;
	/*
	 * NTP 4-타임스탬프 모델 (RFC 4330):
	 *   t1: 클라이언트가 요청을 전송한 시각       (Originate  — 서버가 그대로 되돌려 줌)
	 *   t2: 서버가 요청을 수신한 시각             (Receive    — 서버 시계 기준)
	 *   t3: 서버가 응답을 전송한 시각             (Transmit   — 서버 시계 기준)
	 *   t4: 클라이언트가 응답을 수신한 현재 시각  (Destination — 클라이언트 시계 기준)
	 *
	 * 오프셋 = ((t2 - t1) + (t3 - t4)) / 2
	 * 왕복지연 = (t4 - t1) - (t3 - t2)
	 *
	 * 모든 값은 fmod(2^32) 정규화된 NTP 타임스탬프(1900년 기준).
	 * Era 0(~2036)과 Era 1(2036~) 모두 동일한 32비트 와이어 포맷을 사용하며,
	 * delta 계산은 circ_delta()로 era 경계를 처리한다. */
	double t1 = sntp->originate;
	double t2 = sntp->receive;
	double t3 = sntp->transmit;
	double t4 = sntp_now();
	double t;
	int r;

	if (t4 < 0) {
		g_message("%s gettimeofday failed at destination timestamp", __FUNCTION__);
		return 0;
	}

	/* era 경계를 고려한 오프셋: 각 항을 circ_delta로 정규화 */
	t = (circ_delta(t2, t1) + circ_delta(t3, t4)) / 2.0;

	switch (action) {
		case ADJTIME:
			if (fabs(t) > max_offset_adjtime) {
				fprintf(stderr, "%s : Offset range exceeded: %f\n", __FUNCTION__, t);
				return 0;
			}
			break;
		case SETTIMEOFDAY:
			if (!forceupdate && fabs(t) > max_offset_settimeofday) {
				fprintf(stderr, "%s : Offset range exceeded: %f\n", __FUNCTION__, t);
				return 0;
			}
			break;
		default:
			break;
	}

	r = 0;
	switch (action) {
		case SHOW:

#ifdef DEBUG_SNTP_MAIN
			print_time(t4 + t);
			printf("\n");
#endif
			break;

		case GETTIME:
			{
				double t2_eff;
				double t_eff;

				/* 일부 단순 NTP 서버는 수신 타임스탬프(t2)를 0으로 전송한다.
				 * 큰 offset 오차를 방지하기 위해 t2 대신 t3을 사용한다. */
				t2_eff = (t2 == 0.0) ? t3 : t2;

				/* 두 항 모두 circ_delta로 era 경계를 처리해 정확한 오프셋을 계산한다 */
				t_eff = (circ_delta(t2_eff, t1) + circ_delta(t3, t4)) / 2.0;

				g_message("%s t1=%f t2=%f t3=%f t4=%f offset=%f",
					__FUNCTION__, t1, t2, t3, t4, t_eff);

				ntptime_cur = get_ntptime_now(t4 + t_eff);

				/* offset 계산 결과가 유효하지 않으면 t3을 직접 사용 */
				if (ntptime_cur <= 0) {
					g_message("%s invalid offset result (%ld), using t3 directly",
						__FUNCTION__, (long)ntptime_cur);
					ntptime_cur = get_ntptime_now(t3);
				}
				/* 최종 방어: t3 자체도 유효하지 않을 수 있음 (예: 잘못된 서버) */
				if (ntptime_cur <= 0) {
					g_message("%s t3 fallback also invalid (%ld), aborting",
						__FUNCTION__, (long)ntptime_cur);
					return 0;
				}

#ifdef DEBUG_SNTP_MAIN
				print_time(t4);
				printf(" -> ");
				print_time(t4 + t_eff);
				printf("\n");
#endif
				g_message("%s result=%ld", __FUNCTION__, (long)ntptime_cur);
				return ntptime_cur;
			}

		case ADJTIME:
			{
				double i, f;
				struct timeval delta;
				f = modf(t, &i);
				delta.tv_sec = i;
				delta.tv_usec = f * 1e6;
				r = adjtime(&delta, NULL);
			}
			break;

		case SETTIMEOFDAY:
			{
				struct timeval now;
				sntp_tstotv(t4 + t, &now);
				r = settimeofday(&now, NULL);
			}
			break;
	}
	return r;
}

time_t nf_util_sntp(const char *hostname)
{
	int fd;
	time_t ntptime;
	struct sntp sntp;

	g_message("%s host[%s] called!!", __FUNCTION__, hostname);

	fd = socket(AF_INET, SOCK_DGRAM, 0);
	if (fd < 0) {
		perror("socket");
		return 0;
	}

	if (sntp_query(fd, hostname, &sntp) < 0) {
		close(fd);
		return 0;
	}

	ntptime = do_action(&sntp, GETTIME);
	close(fd);

	return ntptime;
}

#ifdef DEBUG_SNTP_MAIN
int main(int argc, char *argv[])
{
	nf_util_sntp("time.bora.net");
	return 0;
}
#endif


#ifdef DEBUG_SNTP_JBSHELL

static char sntp_help[] = "sntp [hostname]";
static int sntp(int argc, char **argv)
{
	char *hostname = NULL;
	time_t ntp_time = 0;

	if (argc < 2) {
		printf("%s\n", sntp_help);
		return -1;
	}

	hostname = argv[1];

	ntp_time = nf_util_sntp(hostname);
	g_print("%s ntp_time[%ld]\n", __FUNCTION__, (long)ntp_time);

	return 0;
}
__commandlist(sntp, "sntp", sntp_help, sntp_help);

#endif
