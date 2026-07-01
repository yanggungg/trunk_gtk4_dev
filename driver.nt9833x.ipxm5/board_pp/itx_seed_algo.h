#ifndef __ITX_SEED_ALGO_H__
#define __ITX_SEED_ALGO_H__

#define KC0 	0x9e3779b9
#define KC1 	0x3c6ef373
#define KC2 	0x78dde6e6
#define KC3 	0xf1bbcdcc
#define KC4 	0xe3779b99
#define KC5 	0xc6ef3733
#define KC6 	0x8dde6e67
#define KC7 	0x1bbcdccf
#define KC8 	0x3779b99e
#define KC9 	0x6ef3733c
#define KC10	0xdde6e678
#define KC11	0xbbcdccf1
#define KC12	0x779b99e3
#define KC13	0xef3733c6
#define KC14	0xde6e678d
#define KC15	0xbcdccf1b

#define AI_ECB					1
#define AI_CBC					2
#define AI_OFB					3
#define AI_CFB					4

#define AI_NO_PADDING			1	//	Padding ¾øÀ½(ÀÔ·ÂÀÌ 16¹ÙÀÌÆ®ÀÇ ¹è¼ö)
#define AI_PKCS_PADDING			2	//	paddingµÇ´Â ¹ÙÀÌÆ® ¼ö·Î padding
#define SEED_BLOCK_LEN			16	//	in BYTEs
#define SEED_USER_KEY_LEN		16	//	in BYTEs
#define SEED_NO_ROUNDS			16
#define SEED_NO_ROUNDKEY		(2*SEED_NO_ROUNDS)	//in DWORDs
#define ENC_TYPE		0
#define DEC_TYPE		1

//error code
#define CTR_SUCCESS			0
#define NULL_PTR_ERROR			0x0001  //	ÆÄ¶ó¹ÌÅÍ¿¡ NULL Æ÷ÀÎÅÍ°¡ ÀÔ·ÂµÊ.
#define CTR_FATAL_ERROR			0x1001
#define CTR_INVALID_USERKEYLEN		0x1002	//	ºñ¹ÐÅ°ÀÇ ±æÀÌ°¡ ºÎÀûÀýÇÔ.
#define CTR_PAD_CHECK_ERROR		0x1003	//	
#define CTR_DATA_LEN_ERROR		0x1004	//	Æò¹®ÀÇ ±æÀÌ°¡ ºÎÀûÀýÇÔ.
#define CTR_CIPHER_LEN_ERROR		0x1005	//	¾ÏÈ£¹®ÀÌ ºí·ÏÀÇ ¹è¼ö°¡ ¾Æ´Ô.
#define RET_VAL		unsigned int
#define DWORD		unsigned int
#define BYTE		unsigned char

typedef struct {
	DWORD ModeID;				//	ECB or CBC
	DWORD PadType;			//	ºí·Ï¾ÏÈ£ÀÇ Padding type
	BYTE IV[SEED_BLOCK_LEN];		//	Initial Vector
	BYTE ChainVar[SEED_BLOCK_LEN];	//	Chaining Variable
	BYTE Buffer[SEED_BLOCK_LEN];		//	Buffer for unfilled block
	DWORD BufLen; 			//	BufferÀÇ À¯È¿ ¹ÙÀÌÆ® ¼ö
	DWORD RoundKey[SEED_NO_ROUNDKEY];	//	¶ó¿îµå Å°ÀÇ DWORD ¼ö
} SEED_ALG_INFO;

#if defined(_MSC_VER)
#define ROTL_DWORD(x, n) _lrotl((x), (n))
#define ROTR_DWORD(x, n) _lrotr((x), (n))
#else
#define ROTL_DWORD(x, n) ( (DWORD)((x) << (n)) | (DWORD)((x) >> (32-(n))) )
#define ROTR_DWORD(x, n) ( (DWORD)((x) >> (n)) | (DWORD)((x) << (32-(n))) )
#endif

////////	reverse the byte order of DWORD(DWORD:4-bytes integer) and WORD.
#define ENDIAN_REVERSE_DWORD(dwS)	( (ROTL_DWORD((dwS),  8) & 0x00ff00ff)	\
									 | (ROTL_DWORD((dwS), 24) & 0xff00ff00) )

////////	move DWORD type to BYTE type and BYTE type to DWORD type
#if 0
////	Big-Endian machine
#define BIG_B2D(B, D)		D = *(DWORD *)(B)
#define BIG_D2B(D, B)		*(DWORD *)(B) = (DWORD)(D)
#define LITTLE_B2D(B, D)	D = ENDIAN_REVERSE_DWORD(*(DWORD *)(B))
#define LITTLE_D2B(D, B)	*(DWORD *)(B) = ENDIAN_REVERSE_DWORD(D)
#else
////	Little-Endian machine
#define BIG_B2D(B, D)		D = ENDIAN_REVERSE_DWORD(*(DWORD *)(B))
#define BIG_D2B(D, B)		*(DWORD *)(B) = ENDIAN_REVERSE_DWORD(D)
#define LITTLE_B2D(B, D)	D = *(DWORD *)(B)
#define LITTLE_D2B(D, B)	*(DWORD *)(B) = (DWORD)(D)
#endif

#define EncRoundKeyUpdate0(K, A, B, C, D, KC) {					\
	T0 = A; 								\
	A = (A>>8) ^ (B<<24);							\
	B = (B>>8) ^ (T0<<24);							\
	T0 = A + C - KC;							\
	T1 = B + KC - D;							\
	(K)[0] = SEED_SL[0][(T0    )&0xFF] ^ SEED_SL[1][(T0>> 8)&0xFF]		\
		   ^ SEED_SL[2][(T0>>16)&0xFF] ^ SEED_SL[3][(T0>>24)&0xFF];	\
	(K)[1] = SEED_SL[0][(T1    )&0xFF] ^ SEED_SL[1][(T1>> 8)&0xFF]		\
		   ^ SEED_SL[2][(T1>>16)&0xFF] ^ SEED_SL[3][(T1>>24)&0xFF];	\
}

#define EncRoundKeyUpdate1(K, A, B, C, D, KC) {					\
	T0 = C; 								\
	C = (C<<8) ^ (D>>24);							\
	D = (D<<8) ^ (T0>>24);							\
	T0 = A + C - KC;							\
	T1 = B + KC - D;							\
	(K)[0] = SEED_SL[0][(T0    )&0xFF] ^ SEED_SL[1][(T0>> 8)&0xFF]		\
		   ^ SEED_SL[2][(T0>>16)&0xFF] ^ SEED_SL[3][(T0>>24)&0xFF];	\
	(K)[1] = SEED_SL[0][(T1    )&0xFF] ^ SEED_SL[1][(T1>> 8)&0xFF]		\
		   ^ SEED_SL[2][(T1>>16)&0xFF] ^ SEED_SL[3][(T1>>24)&0xFF];	\
}

#define BlockCopy(pbDst, pbSrc) {			\
	((DWORD *)(pbDst))[0] = ((DWORD *)(pbSrc))[0];	\
	((DWORD *)(pbDst))[1] = ((DWORD *)(pbSrc))[1];	\
	((DWORD *)(pbDst))[2] = ((DWORD *)(pbSrc))[2];	\
	((DWORD *)(pbDst))[3] = ((DWORD *)(pbSrc))[3];	\
}

#define BlockXor(pbDst, phSrc1, phSrc2) {					\
	((DWORD *)(pbDst))[0] = ((DWORD *)(phSrc1))[0]				\
						  ^ ((DWORD *)(phSrc2))[0];	\
	((DWORD *)(pbDst))[1] = ((DWORD *)(phSrc1))[1]				\
						  ^ ((DWORD *)(phSrc2))[1];	\
	((DWORD *)(pbDst))[2] = ((DWORD *)(phSrc1))[2]				\
						  ^ ((DWORD *)(phSrc2))[2];	\
	((DWORD *)(pbDst))[3] = ((DWORD *)(phSrc1))[3]				\
						  ^ ((DWORD *)(phSrc2))[3];	\
}

#define SeedRound(A,B,C,D, K) {							\
	DWORD T0, T1;								\
	T0 = C ^ (K)[0];							\
	T1 = D ^ (K)[1];							\
	T1 ^= T0;								\
	T1 = SEED_SL[0][(T1    )&0xFF] ^ SEED_SL[1][(T1>> 8)&0xFF]		\
	   ^ SEED_SL[2][(T1>>16)&0xFF] ^ SEED_SL[3][(T1>>24)&0xFF];		\
	T0 += T1;								\
	T0 = SEED_SL[0][(T0    )&0xFF] ^ SEED_SL[1][(T0>> 8)&0xFF]		\
	   ^ SEED_SL[2][(T0>>16)&0xFF] ^ SEED_SL[3][(T0>>24)&0xFF];		\
	T1 += T0;								\
	T1 = SEED_SL[0][(T1    )&0xFF] ^ SEED_SL[1][(T1>> 8)&0xFF]		\
	   ^ SEED_SL[2][(T1>>16)&0xFF] ^ SEED_SL[3][(T1>>24)&0xFF];		\
	T0 += T1;								\
	A ^= T0; B ^= T1;							\
}

#define CMD_SEED_DATA_LEN 224
#define ITX_PROTECT_DATA_PARAM_MAX_LEN						32
#define ITX_PROTECT_DATA_PARAM_MAGIC						"ITXR"
typedef struct _ITX_PROTECT_DATA_PARAM_T
{
    u_char    magic[4];
    u_char    eth_addr[ITX_PROTECT_DATA_PARAM_MAX_LEN];
    u_char    pannel_type[ITX_PROTECT_DATA_PARAM_MAX_LEN];
    u_char    rc_type[ITX_PROTECT_DATA_PARAM_MAX_LEN];          
    u_char    hw_ver[ITX_PROTECT_DATA_PARAM_MAX_LEN];
    u_char    serial_match[ITX_PROTECT_DATA_PARAM_MAX_LEN];
    u_char    serial_rand[ITX_PROTECT_DATA_PARAM_MAX_LEN];

	u_char    reserved[28];

} ITX_PROTECT_DATA_PARAM;
#endif
