#pragma once
#include <ws2tcpip.h>
#include <list>
#include <map>
#include <vector>

#include "RingBuffer.h"
#include "MemoryPool.h"
#include "SerializeBuffer.h"
#include "Packet.h"


#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "winmm.lib")

#define MAX_SET 235
#define SECTOR_SIZE 150
#define dfSECTOR_MAX_Y ((dfRANGE_MOVE_BOTTOM + SECTOR_SIZE - 1) / SECTOR_SIZE)
#define dfSECTOR_MAX_X ((dfRANGE_MOVE_RIGHT + SECTOR_SIZE - 1) / SECTOR_SIZE)

#define SEND_SECTOR_SIZE 16
#define ATTACK_TARGET_CNT 100

#define dfLOG_LEVEL_DEBUG		0
#define dfLOG_LEVEL_ERROR		2
#define dfLOG_LEVEL_SYSTEM		1


#define _LOG(LogLevel, fmt, ...)						\
do {													\
	if (g_iLogLevel <= LogLevel)						\
	{													\
		wsprintf(g_szLogBuff, fmt, ##__VA_ARGS__);		\
		Log(g_szLogBuff, LogLevel);						\
	}													\
} while (0)												\

struct CAutoClear
{
	CPacket* pkt;
	CAutoClear(CPacket* pkt) : pkt(pkt) {}
	~CAutoClear()
	{
		if (pkt != nullptr)
		{
			pkt->Clear();
		}
	}
};


struct st_SESSION
{
	SOCKET          Socket;
	int             dwSessionID;
	CRingBuffer     RecvQ;
	CRingBuffer     SendQ;
	int				SetNum;
	unsigned int    dwLastRecvTime;
	bool			bDeletePending;

	st_SESSION() : Socket(INVALID_SOCKET), dwSessionID(0), dwLastRecvTime(3) {}

	~st_SESSION() {}
};

struct st_SECTOR_POS
{
	int	iX;
	int	iY;

	bool operator ==(const st_SECTOR_POS& other) const
	{
		if (iX != other.iX) return false;
		return iY == other.iY;
	}

};

struct st_SECTOR_AROUND
{
	int		iCount;
	st_SECTOR_POS	Around[9];
};

struct st_CHARACTER
{
	st_SESSION* pSession;
	int		dwSessionID;

	int		dwAction;
	BYTE		byDirection;
	BYTE		byMoveDirection;

	short		shX;
	short		shY;

	st_SECTOR_POS	CurSector;
	st_SECTOR_POS	OldSector;

	char			chHP;

	st_CHARACTER() : pSession(nullptr), dwSessionID(0), dwAction(0),
		byDirection(dfPACKET_MOVE_DIR_RR), byMoveDirection(dfPACKET_MOVE_DIR_RR),
		shX(0), shY(0), chHP(100) {
	}

	~st_CHARACTER() {}
};

extern int		g_iLogLevel;		// 출력.저장 대상의 로그 레벨
extern WCHAR		g_szLogBuff[1024];	// 로그 저장시 필요한 임시 버퍼

extern double elapsedSinceLastLogic;

extern CPacket recvPacket;
extern CPacket sendPacket;

extern std::list<st_SESSION*> del_list;
extern std::map<SOCKET, st_SESSION*> g_SessionMap;
extern std::map<int, st_CHARACTER*> g_CharacterMap;
extern std::list<st_CHARACTER*> g_Sector[dfSECTOR_MAX_Y][dfSECTOR_MAX_X];
extern std::vector<st_SESSION*> g_wsetVector;