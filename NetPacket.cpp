#include "NetPacket.h"
#include "NetWork.h"
#include "ToolFunction.h"
#include "StructSet.h"
#include "MakePacket.h"
#include <set>

bool netPacket_MoveStart(st_SESSION* session, CPacket* recv_packet)
{
	st_CHARACTER* tmp_char = FindCharacter(session->dwSessionID);
	if (tmp_char == nullptr || tmp_char->chHP <= 0)
	{
		return false;
	}

	short X;
	short Y;

	*recv_packet >> tmp_char->byMoveDirection;
	*recv_packet >> X;
	*recv_packet >> Y;

	// Sync 검사 및 Sector 이동 검사.
	SyncCheck(tmp_char, &X, &Y);
	tmp_char->dwAction = 1;
	SectorMove(tmp_char);

	mpMoveStart(&sendPacket, tmp_char->dwSessionID, tmp_char->byMoveDirection,
		tmp_char->shX, tmp_char->shY);
	SendPacket_Around(session, &sendPacket, false);

	return true;
}

bool netPacket_MoveStop(st_SESSION* session, CPacket* recv_packet)
{
	st_CHARACTER* tmp_char = FindCharacter(session->dwSessionID);
	if (tmp_char == nullptr || tmp_char->chHP <= 0)
	{
		return false;
	}

	short X;
	short Y;

	*recv_packet >> tmp_char->byMoveDirection;
	*recv_packet >> X;
	*recv_packet >> Y;

	// Sync 검사 및 Sector 이동 검사.
	SyncCheck(tmp_char, &X, &Y);
	tmp_char->dwAction = 0;
	SectorMove(tmp_char);


	mpMoveStop(&sendPacket, tmp_char->dwSessionID, tmp_char->byMoveDirection,
		tmp_char->shX, tmp_char->shY);
	SendPacket_Around(session, &sendPacket, false);

	return true;
}

bool netPacket_Attack1(st_SESSION* session, CPacket* recv_packet)
{
	st_CHARACTER* tmp_char = FindCharacter(session->dwSessionID);
	if (tmp_char == nullptr || tmp_char->chHP <= 0)
	{
		return false;
	}

	short X;
	short Y;

	*recv_packet >> tmp_char->byMoveDirection;
	*recv_packet >> X;
	*recv_packet >> Y;



	// Sync 검사 및 Sector 이동 검사.
	SyncCheck(tmp_char, &X, &Y);
	SectorMove(tmp_char);

	mpAttack1(&sendPacket, tmp_char->dwSessionID, tmp_char->byMoveDirection,
		tmp_char->shX, tmp_char->shY);
	SendPacket_Around(session, &sendPacket, false);

	DamageSector(tmp_char, dfATTACK1_RANGE_X, dfATTACK1_RANGE_Y, dfATTACK1_DAMAGE);

	return true;
}

bool netPacket_Attack2(st_SESSION* session, CPacket* recv_packet)
{

	st_CHARACTER* tmp_char = FindCharacter(session->dwSessionID);
	if (tmp_char == nullptr || tmp_char->chHP <= 0)
	{
		return false;
	}

	short X;
	short Y;

	*recv_packet >> tmp_char->byMoveDirection;
	*recv_packet >> X;
	*recv_packet >> Y;


	// Sync 검사 및 Sector 이동 검사.
	SyncCheck(tmp_char, &X, &Y);
	SectorMove(tmp_char);

	mpAttack2(&sendPacket, tmp_char->dwSessionID, tmp_char->byMoveDirection,
		tmp_char->shX, tmp_char->shY);
	SendPacket_Around(session, &sendPacket, false);

	DamageSector(tmp_char, dfATTACK2_RANGE_X, dfATTACK2_RANGE_Y, dfATTACK2_DAMAGE);

	return true;
}

bool netPacket_Attack3(st_SESSION* session, CPacket* recv_packet)
{
	st_CHARACTER* tmp_char = FindCharacter(session->dwSessionID);
	if (tmp_char == nullptr || tmp_char->chHP <= 0)
	{
		return false;
	}

	short X;
	short Y;

	*recv_packet >> tmp_char->byMoveDirection;
	*recv_packet >> X;
	*recv_packet >> Y;

	// Sync 검사 및 Sector 이동 검사.
	SyncCheck(tmp_char, &X, &Y);
	SectorMove(tmp_char);

	mpAttack3(&sendPacket, tmp_char->dwSessionID, tmp_char->byMoveDirection,
		tmp_char->shX, tmp_char->shY);
	SendPacket_Around(session, &sendPacket, false);

	DamageSector(tmp_char, dfATTACK3_RANGE_X, dfATTACK3_RANGE_Y, dfATTACK3_DAMAGE);

	return true;
}

bool netPacket_Echo(st_SESSION* session, CPacket* recv_packet)
{
	st_CHARACTER* tmp_char = FindCharacter(session->dwSessionID);
	if (tmp_char == nullptr || tmp_char->chHP <= 0)
	{
		return false;
	}

	long time;

	*recv_packet >> time;
	mpEcho(&sendPacket, time);
	SendPacket_Unicast(session, &sendPacket);

	return true;
}

void SyncCheck(st_CHARACTER* tmp_char, short* X, short* Y)
{
	// 위치값이 차이 날시 syncPacket
	if (abs(tmp_char->shX - *X) > dfERROR_RANGE || abs(tmp_char->shY - *Y) > dfERROR_RANGE)
	{
		//_LOG(dfLOG_LEVEL_ERROR, L"SYNC PACKET SEND");
		mpSync(&sendPacket, tmp_char->dwSessionID, tmp_char->shX, tmp_char->shY);
		SendPacket_Around(tmp_char->pSession, &sendPacket, true);

		*X = tmp_char->shX;
		*Y = tmp_char->shY;

		//_LOG(dfLOG_LEVEL_ERROR, L"RECV POS X : %d POS Y : %d, CUR POS X : %d POS Y : %d", X, Y, tmp_char->shX, tmp_char->shY);

	}
	tmp_char->shX = *X;
	tmp_char->shY = *Y;

}

void SectorUpdate()
{
}
