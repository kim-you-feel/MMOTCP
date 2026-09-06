#include "Network.h"
#include "StructSet.h"
#include "NetPacket.h"
#include "MakePacket.h"
#include "profiler.h"

unsigned int allocID = 0;
unsigned int dwCurrentTick = 0;
bool del_flag = false;

std::list<st_SESSION*> del_list;

SOCKET g_listenSocket = INVALID_SOCKET;
std::map<SOCKET, st_SESSION*> g_SessionMap;
std::map<int, st_CHARACTER*> g_CharacterMap;
std::list<st_CHARACTER*> g_Sector[dfSECTOR_MAX_Y][dfSECTOR_MAX_X];
std::vector<st_SESSION*> g_wsetVector;


MemoryPool<st_SESSION> sessionPool(15000, true);
MemoryPool<st_CHARACTER> characterPool(15000, true);


FD_SET originalrset[MAX_SET];

FD_SET rset[MAX_SET];
FD_SET wset[MAX_SET];

CPacket recvPacket;
CPacket sendPacket;


void LoadData()
{


}

void Err()
{
	int errcode = WSAGetLastError();

	_LOG(dfLOG_LEVEL_ERROR, L"ERRCODE : %d", errcode);
}


void netStartUP()
{
	WSADATA wsadata;
	WSAStartup(MAKEWORD(2, 2), &wsadata);

	g_listenSocket = socket(AF_INET, SOCK_STREAM, 0);

	if (g_listenSocket == INVALID_SOCKET)
	{
		Err();
	}

	SOCKADDR_IN serverAddr;
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(20000);
	serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);


	bind(g_listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

	listen(g_listenSocket, SOMAXCONN_HINT(1000));

	u_long on = 1;
	ioctlsocket(g_listenSocket, FIONBIO, &on);

	for (int i = 0; i < MAX_SET; i++)
	{
		FD_ZERO(&originalrset[i]);
		FD_ZERO(&wset[i]);

	}
	FD_SET(g_listenSocket, &originalrset[0]);


}

void Update()
{
	

	short oldX;
	short oldY;

	dwCurrentTick = GetTickCount();
	
	//SectorLog();

	std::map<int, st_CHARACTER*>::iterator iter;
	for (iter = g_CharacterMap.begin(); iter != g_CharacterMap.end(); iter++)
	{
		st_CHARACTER* tmp_char = iter->second;

		if (tmp_char->chHP == 0)
		{
			DeleteCharacter(tmp_char->pSession);
			continue;
		}

		if (dwCurrentTick - tmp_char->pSession->dwLastRecvTime > dfNETWORK_PACKET_RECV_TIMEOUT)
		{
			DeleteCharacter(tmp_char->pSession);
			continue;
		}

		if (tmp_char->shX < 0 || tmp_char->shX > dfRANGE_MOVE_RIGHT ||
			tmp_char->shY < 0 || tmp_char->shY > dfRANGE_MOVE_BOTTOM)
		{
			_LOG(dfLOG_LEVEL_ERROR, L"UPDATE > WRONG POINT ERR");

		}

	

		if (tmp_char->dwAction == 1)
		{
			int CheckX;
			int CheckY;
			switch (tmp_char->byMoveDirection)
			{
			case dfPACKET_MOVE_DIR_LL:
				CheckX = tmp_char->shX - static_cast<int>(std::floor(150.0 * elapsedSinceLastLogic));
				CheckY = tmp_char->shY;
				if (CharacterMoveCheck(CheckX, CheckY))
				{
					tmp_char->shX -= static_cast<int>(std::floor(150.0 * elapsedSinceLastLogic));
				}
				break;

			case dfPACKET_MOVE_DIR_LU:
				CheckX = tmp_char->shX - static_cast<int>(std::floor(150.0 * elapsedSinceLastLogic));
				CheckY = tmp_char->shY - static_cast<int>(std::floor(100.0 * elapsedSinceLastLogic));
				if (CharacterMoveCheck(CheckX, CheckY))
				{
					tmp_char->shX -= static_cast<int>(std::floor(150.0 * elapsedSinceLastLogic));
					tmp_char->shY -= static_cast<int>(std::floor(100.0 * elapsedSinceLastLogic));
				}
				break;

			case dfPACKET_MOVE_DIR_UU:
				CheckX = tmp_char->shX;
				CheckY = tmp_char->shY - static_cast<int>(std::floor(100.0 * elapsedSinceLastLogic));
				if (CharacterMoveCheck(CheckX, CheckY))
				{
					tmp_char->shY -= static_cast<int>(std::floor(100.0 * elapsedSinceLastLogic));
				}
				break;

			case dfPACKET_MOVE_DIR_RU:

				CheckX = tmp_char->shX + (150 * elapsedSinceLastLogic);
				CheckY = tmp_char->shY - static_cast<int>(std::floor(100.0 * elapsedSinceLastLogic));
				if (CharacterMoveCheck(CheckX, CheckY))
				{
					tmp_char->shX += (150 * elapsedSinceLastLogic);
					tmp_char->shY -= static_cast<int>(std::floor(100.0 * elapsedSinceLastLogic));
				}
				break;

			case dfPACKET_MOVE_DIR_RR:
				
				CheckX = tmp_char->shX + (150 * elapsedSinceLastLogic);
				CheckY = tmp_char->shY;
				if (CharacterMoveCheck(CheckX, CheckY))
				{
					tmp_char->shX += (150 * elapsedSinceLastLogic);
				}
				break;

			case dfPACKET_MOVE_DIR_RD:
				CheckX = tmp_char->shX + (150 * elapsedSinceLastLogic);
				CheckY = tmp_char->shY + (100 * elapsedSinceLastLogic);
				if (CharacterMoveCheck(CheckX, CheckY))
				{
					tmp_char->shX += (150 * elapsedSinceLastLogic);
					tmp_char->shY += (100 * elapsedSinceLastLogic);
				}
				break;

			case dfPACKET_MOVE_DIR_DD:
				CheckX = tmp_char->shX;
				CheckY = tmp_char->shY + (100 * elapsedSinceLastLogic);
				if (CharacterMoveCheck(CheckX, CheckY))
				{
					tmp_char->shY += (100 * elapsedSinceLastLogic);
				}
				break;

			case dfPACKET_MOVE_DIR_LD:
				CheckX = tmp_char->shX - static_cast<int>(std::floor(150.0 * elapsedSinceLastLogic));
				CheckY = tmp_char->shY + (100 * elapsedSinceLastLogic);
				if (CharacterMoveCheck(CheckX, CheckY))
				{
					tmp_char->shX -= static_cast<int>(std::floor(150.0 * elapsedSinceLastLogic));
					tmp_char->shY += (100 * elapsedSinceLastLogic);
				}
				break;
			}
		}
		if (tmp_char->dwAction == 1)
		{
			SectorMove(tmp_char);
		}

		if (tmp_char->pSession->SendQ.getUseSize() != 0)
		{
			g_wsetVector.push_back(tmp_char->pSession);
		}
	}

	

}

void SectorMove(st_CHARACTER* character)
{
	

	bool xflag = false;
	bool yflag = false;
	char tmpDirection = 0;

	int offsetX = 0;
	int offsetY = 0;


	st_SECTOR_POS oldSec = character->CurSector;
	st_SECTOR_POS curSec;
	curSec.iX = character->shX / SECTOR_SIZE;
	curSec.iY = character->shY / SECTOR_SIZE;

	if (curSec.iX < 0 || curSec.iX > 64 ||
		curSec.iX < 0 || curSec.iY > 64)
	{
		_LOG(dfLOG_LEVEL_ERROR, L"SECTORMOVE > WRONG POINT ERR");
	}

	if (oldSec.iX == curSec.iX && oldSec.iY == curSec.iY)
	{
		return;
	}


	if (oldSec.iX != curSec.iX)
	{
		// Sector X 이동
		xflag = true;

	}

	if (oldSec.iY != curSec.iY)
	{
		// Sector Y 이동
		yflag = true;
	}

	offsetX = curSec.iX - oldSec.iX;
	offsetY = curSec.iY - oldSec.iY;

	// 어느 섹터에서 넘어왔는지 결정.
	if (offsetX > 0)
	{
		if (offsetY > 0)
		{
			tmpDirection = dfPACKET_MOVE_DIR_RD;
		}
		else if (offsetY < 0)
		{
			tmpDirection = dfPACKET_MOVE_DIR_RU;
		}
		else
		{
			tmpDirection = dfPACKET_MOVE_DIR_RR;
		}
	}
	else if (offsetX < 0)
	{
		if (offsetY > 0)
		{
			tmpDirection = dfPACKET_MOVE_DIR_LD;
		}
		else if (offsetY < 0)
		{
			tmpDirection = dfPACKET_MOVE_DIR_LU;
		}
		else
		{
			tmpDirection = dfPACKET_MOVE_DIR_LL;
		}
	}
	else
	{
		if (offsetY > 0)
		{
			tmpDirection = dfPACKET_MOVE_DIR_DD;
		}
		else if (offsetY < 0)
		{
			tmpDirection = dfPACKET_MOVE_DIR_UU;
		}
	}

	g_Sector[oldSec.iY][oldSec.iX].remove(character);
	g_Sector[curSec.iY][curSec.iX].push_back(character);

	character->CurSector = curSec;

	if (xflag == true && yflag == true)
	{
		DiagonalMove(tmpDirection, character);
	}
	else
	{
		StraightMove(tmpDirection, character);
	}

}

void DiagonalMove(BYTE byMoveDirection, st_CHARACTER* character)
{
	st_SECTOR_AROUND tmp_del_around;
	st_SECTOR_AROUND tmp_add_around;
	GetSectorAround(character->CurSector.iX, character->CurSector.iY, &tmp_add_around);

	switch (byMoveDirection)
	{
		case dfPACKET_MOVE_DIR_LU:
			GetSectorAround(character->CurSector.iX + 1, character->CurSector.iY + 1, &tmp_del_around);

			for (int i = 0; i < 9; i++)
			{
				int delX = tmp_del_around.Around[i].iX;
				int delY = tmp_del_around.Around[i].iY;
				int addX = tmp_add_around.Around[i].iX;
				int addY = tmp_add_around.Around[i].iY;
				if (i == 2 || i == 5 || i == 8 || i == 7 || i == 6)
				{
					DeleteSector(delX, delY, character);
				}

				if (i == 0 || i == 1 || i == 2 || i == 3 || i == 6)
				{

					AddSector(addX, addY, character);
				}
			}
			break;
		case dfPACKET_MOVE_DIR_RU:
			GetSectorAround(character->CurSector.iX - 1, character->CurSector.iY + 1, &tmp_del_around);

			for (int i = 0; i < 9; i++)
			{
				int delX = tmp_del_around.Around[i].iX;
				int delY = tmp_del_around.Around[i].iY;
				int addX = tmp_add_around.Around[i].iX;
				int addY = tmp_add_around.Around[i].iY;
				
				if (i == 0 || i == 3 || i == 6 || i == 7 || i == 8)
				{
					DeleteSector(delX, delY, character);
				}

				if (i == 0 || i == 1 || i == 2 || i == 5 || i == 8)
				{

					AddSector(addX, addY, character);
				}
			}

			break;

		case dfPACKET_MOVE_DIR_LD:
			GetSectorAround(character->CurSector.iX + 1, character->CurSector.iY - 1, &tmp_del_around);

			for (int i = 0; i < 9; i++)
			{
				int delX = tmp_del_around.Around[i].iX;
				int delY = tmp_del_around.Around[i].iY;
				int addX = tmp_add_around.Around[i].iX;
				int addY = tmp_add_around.Around[i].iY;

				if (i == 0 || i == 1 || i == 2 || i == 5 || i == 8)
				{
					DeleteSector(delX, delY, character);
				}

				if (i == 0 || i == 3 || i == 6 || i == 7 || i == 8)
				{
					AddSector(addX, addY, character);
				}
			
			}
			break;

		case dfPACKET_MOVE_DIR_RD:
			GetSectorAround(character->CurSector.iX - 1, character->CurSector.iY - 1, &tmp_del_around);


			for (int i = 0; i < 9; i++)
			{
				int delX = tmp_del_around.Around[i].iX;
				int delY = tmp_del_around.Around[i].iY;
				int addX = tmp_add_around.Around[i].iX;
				int addY = tmp_add_around.Around[i].iY;

				if (i == 0 || i == 1 || i == 2 || i == 3 || i == 6)
				{
					DeleteSector(delX, delY, character);
				}

				if (i == 2 || i == 5 || i == 8 || i == 7 || i == 6)
				{
					AddSector(addX, addY, character);
				}

			}
			break;

	default:
		_LOG(dfLOG_LEVEL_ERROR, L"errfunc : DiagonalMove");
		_LOG(dfLOG_LEVEL_ERROR, L"Character MoveDirection : %d", character->byMoveDirection);
		break;
	}
}

void StraightMove(BYTE byMoveDirection, st_CHARACTER* character)
{
	st_SECTOR_AROUND tmp_del_around;
	st_SECTOR_AROUND tmp_add_around;
	GetSectorAround(character->CurSector.iX, character->CurSector.iY, &tmp_add_around);

	switch (byMoveDirection)
	{
	case dfPACKET_MOVE_DIR_LL:
		GetSectorAround(character->CurSector.iX + 1, character->CurSector.iY, &tmp_del_around);
		for (int i = 0; i < 9; i++)
		{
			int delX = tmp_del_around.Around[i].iX;
			int delY = tmp_del_around.Around[i].iY;
			int addX = tmp_add_around.Around[i].iX;
			int addY = tmp_add_around.Around[i].iY;

			if (i == 2 || i == 5 || i == 8)
			{
				DeleteSector(delX, delY, character);
			}

			if (i == 0 || i == 3 || i == 6)
			{
				AddSector(addX, addY, character);
			}

		}
		break;

	case dfPACKET_MOVE_DIR_UU:
		GetSectorAround(character->CurSector.iX, character->CurSector.iY + 1, &tmp_del_around);

		for (int i = 0; i < 9; i++)
		{
			int delX = tmp_del_around.Around[i].iX;
			int delY = tmp_del_around.Around[i].iY;
			int addX = tmp_add_around.Around[i].iX;
			int addY = tmp_add_around.Around[i].iY;

			if (i == 6 || i == 7 || i == 8)
			{
				DeleteSector(delX, delY, character);
			}

			if (i == 0 || i == 1 || i == 2)
			{
				AddSector(addX, addY, character);
			}

		}
		break;

	case dfPACKET_MOVE_DIR_RR:
		GetSectorAround(character->CurSector.iX - 1, character->CurSector.iY, &tmp_del_around);

		for (int i = 0; i < 9; i++)
		{
			int delX = tmp_del_around.Around[i].iX;
			int delY = tmp_del_around.Around[i].iY;
			int addX = tmp_add_around.Around[i].iX;
			int addY = tmp_add_around.Around[i].iY;

			
			if (i == 0 || i == 3 || i == 6)
			{
				DeleteSector(delX, delY, character);
			}

			if (i == 2 || i == 5 || i == 8)
			{
				AddSector(addX, addY, character);
			}
		}
		break;

	case dfPACKET_MOVE_DIR_DD:
		GetSectorAround(character->CurSector.iX, character->CurSector.iY - 1, &tmp_del_around);

		for (int i = 0; i < 9; i++)
		{
			int delX = tmp_del_around.Around[i].iX;
			int delY = tmp_del_around.Around[i].iY;
			int addX = tmp_add_around.Around[i].iX;
			int addY = tmp_add_around.Around[i].iY;

			if (i == 0 || i == 1 || i == 2)
			{
				DeleteSector(delX, delY, character);
			}

			if (i == 6 || i == 7 || i == 8)
			{
				AddSector(addX, addY, character);
			}

		}
		break;

	default:
		_LOG(dfLOG_LEVEL_ERROR, L"PACKET PROC");
		break;

	}


}

void AddSector(int tmpX, int tmpY, st_CHARACTER* character)
{
	if ((tmpX < 0 || tmpY < 0) || (tmpX >= dfSECTOR_MAX_X || tmpY >= dfSECTOR_MAX_Y))
	{
		// 올바르지 않은 Sector
		return;
	}
	std::list<st_CHARACTER*>::iterator iter = g_Sector[tmpY][tmpX].begin();
	for (; iter != g_Sector[tmpY][tmpX].end(); iter++)
	{
		mpCreateOhterCharacter(&sendPacket, character->dwSessionID,
			character->byMoveDirection, character->shX,
			character->shY, character->chHP); // Add Sector에 자신을 추가하라고 Send
		SendPacket_Unicast((*iter)->pSession, &sendPacket);
		if (character->dwAction == true)
		{
			mpMoveStart(&sendPacket, character->dwSessionID, character->byMoveDirection,
				character->shX, character->shY);
			SendPacket_Unicast((*iter)->pSession, &sendPacket);
		}
		mpCreateOhterCharacter(&sendPacket, (*iter)->dwSessionID,
			(*iter)->byMoveDirection, (*iter)->shX,
			(*iter)->shY, (*iter)->chHP); // Add Sector에 있는 다른 유저 추가

		SendPacket_Unicast(character->pSession, &sendPacket);

		if ((*iter)->dwAction == true)
		{
			mpMoveStart(&sendPacket, (*iter)->dwSessionID, (*iter)->byMoveDirection,
				(*iter)->shX, (*iter)->shY);
			SendPacket_Unicast(character->pSession, &sendPacket);
		}
	}

}

void DeleteSector(int tmpX, int tmpY, st_CHARACTER* character)
{
	if ((tmpX < 0 || tmpY < 0) || (tmpX >= dfSECTOR_MAX_X || tmpY >= dfSECTOR_MAX_Y))
	{
		// 올바르지 않은 Sector
		return;
	}
	std::list<st_CHARACTER*>::iterator iter = g_Sector[tmpY][tmpX].begin();
	for (; iter != g_Sector[tmpY][tmpX].end(); iter++)
	{
		mpDeleteCharacter(&sendPacket, character->dwSessionID); // Delete Sector에 자신을 삭제하라고 Send
		SendPacket_Unicast((*iter)->pSession, &sendPacket);
		mpDeleteCharacter(&sendPacket, (*iter)->dwSessionID);	// Delete Sector에 있는 다른 유저 삭제
		SendPacket_Unicast(character->pSession, &sendPacket);
	}
}

void DamageSector(st_CHARACTER* tmp_char, int rangeX, int rangeY, int damage)
{
	st_CHARACTER* arr_target[500];
	int target_cnt = 0;

	// 오른쪽을 보고 공격을 했을 경우.
	if (tmp_char->byMoveDirection == dfPACKET_MOVE_DIR_RR)
	{
		st_SECTOR_AROUND tmp_around;
		GetSectorAround(tmp_char->CurSector.iX, tmp_char->CurSector.iY, &tmp_around);

		for (int i = 0; i < 9; i++)
		{
			
			if (i == 0 || i == 3 || i == 6)				// 현재 공격방식이라면 캐릭터 기준 왼쪽 Sector는 해당사항이 없음.
			{
				continue;
			}

			int tmpX = tmp_around.Around[i].iX;
			int tmpY = tmp_around.Around[i].iY;

			// 가져온 Sector가 범위 내의 Sector인지 검사.
			if ((tmpX < 0 || tmpY < 0) || (tmpX >= dfSECTOR_MAX_X || tmpY >= dfSECTOR_MAX_Y))
			{
				continue;
			}

			// 공격 받은 캐릭터 선별.
			std::list<st_CHARACTER*>::iterator iter = g_Sector[tmpY][tmpX].begin();
			for (; iter != g_Sector[tmpY][tmpX].end(); iter++)
			{
				if ((*iter) == tmp_char)
				{
					continue;
				}
				int distX = (*iter)->shX - tmp_char->shX;
				int distY = abs(tmp_char->shY - (*iter)->shY);
				if ((distX >= 0 && distX <= rangeX) && (distY <= rangeY))
				{
					if (target_cnt < 1)
					{
						(*iter)->chHP -= damage;
						if ((*iter)->chHP <= 0) {
							DeleteCharacter((*iter)->pSession);
						}
						else
						{
							arr_target[target_cnt] = (*iter);
							++target_cnt;
						}
					}
				}
			}
		}

		for (int j = 0; j < target_cnt; j++)
		{
			st_CHARACTER* tempCharacter = arr_target[j];
			st_SECTOR_AROUND tmp_around;
			GetSectorAround(tempCharacter->CurSector.iX, tempCharacter->CurSector.iY, &tmp_around);

			mpDamage(&sendPacket, tmp_char->dwSessionID, tempCharacter->dwSessionID, tempCharacter->chHP);
			for (int k = 0; k < 9; k++) 
			{
				if ((tmp_around.Around[k].iX < 0 || tmp_around.Around[k].iY < 0) ||
					(tmp_around.Around[k].iX > dfSECTOR_MAX_Y - 1 || tmp_around.Around[k].iY > dfSECTOR_MAX_X - 1))
				{
					continue;
				}
				SendPacket_SectorOne(tmp_around.Around[k].iX, tmp_around.Around[k].iY, &sendPacket, nullptr);
			}
		}

	}
	if (tmp_char->byMoveDirection == dfPACKET_MOVE_DIR_LL)
	{
		st_SECTOR_AROUND tmp_around;
		GetSectorAround(tmp_char->CurSector.iX, tmp_char->CurSector.iY, &tmp_around);

		for (int i = 0; i < 9; i++)
		{
			if (i == 2 || i == 5 || i == 8)
			{
				continue;
			}

			int tmpX = tmp_around.Around[i].iX;
			int tmpY = tmp_around.Around[i].iY;
			bool occur = false;

			if ((tmpX < 0 || tmpY < 0) || (tmpX >= dfSECTOR_MAX_X || tmpY >= dfSECTOR_MAX_Y))
			{
				continue;
			}


			std::list<st_CHARACTER*>::iterator iter = g_Sector[tmpY][tmpX].begin();
			for (; iter != g_Sector[tmpY][tmpX].end(); iter++)
			{
				if ((*iter) == tmp_char)
				{
					continue;
				}
				int distX = tmp_char->shX - (*iter)->shX;
				int distY = abs(tmp_char->shY - (*iter)->shY);
				if ((distX >= 0 && distX <= rangeX) && (distY <= rangeY))
				{
					if (target_cnt < 1)
					{
						(*iter)->chHP -= damage;
						if ((*iter)->chHP <= 0) {
							DeleteCharacter((*iter)->pSession);
						}
						else
						{
							arr_target[target_cnt] = (*iter);
							++target_cnt;
						}
					}
				}
			}
		}


		for (int j = 0; j < target_cnt; j++)
		{
			st_CHARACTER* tempCharacter = arr_target[j];
			st_SECTOR_AROUND tmp_around;
			GetSectorAround(tempCharacter->CurSector.iX, tempCharacter->CurSector.iY, &tmp_around);

			mpDamage(&sendPacket, tmp_char->dwSessionID, tempCharacter->dwSessionID, tempCharacter->chHP);

			for (int k = 0; k < 9; k++)
			{
				if ((tmp_around.Around[k].iX < 0 || tmp_around.Around[k].iY < 0) ||
					(tmp_around.Around[k].iX > dfSECTOR_MAX_Y - 1 || tmp_around.Around[k].iY > dfSECTOR_MAX_X - 1))
				{
					continue;
				}
				SendPacket_SectorOne(tmp_around.Around[k].iX, tmp_around.Around[k].iY, &sendPacket, nullptr);
			}
		}
	}

}

void netProc_Accept()
{
	PRO_BEGIN("NETPROCACCEPT");
	SOCKET clientSocket;
	sockaddr_in temp_ip;
	int arrlen = sizeof(temp_ip);
	int SetNum = 0;

	while (1) {
		clientSocket = accept(g_listenSocket, (sockaddr*)&temp_ip, &arrlen);

		if (clientSocket == INVALID_SOCKET)
		{
			int err = WSAGetLastError();
			if (err == WSAEWOULDBLOCK)
			{
				break;
			}
			_LOG(dfLOG_LEVEL_ERROR, L"ERRCODE %d", err);
			break;
		}

		for (int i = 0; i < MAX_SET; i++)
		{
			if (originalrset[i].fd_count < 64)
			{
				FD_SET(clientSocket, &originalrset[i]);
				SetNum = i;
				break;
			}
		}

		netProc_CreateCharacter(&clientSocket, SetNum);
	}
	PRO_END("NETPROCACCEPT");

}

void netProc_CreateCharacter(SOCKET* clientSocket, int SetNum)
{
	st_SESSION* tmp_Session = sessionPool.Alloc();
	tmp_Session->Socket = *clientSocket;
	tmp_Session->dwSessionID = allocID;
	tmp_Session->dwLastRecvTime = dwCurrentTick;
	tmp_Session->SetNum = SetNum;
	tmp_Session->bDeletePending = false;
	g_SessionMap.emplace(*clientSocket, tmp_Session);
	allocID++;

	st_CHARACTER* tmp_Character = characterPool.Alloc();
	tmp_Character->pSession = tmp_Session;
	tmp_Character->dwSessionID = tmp_Session->dwSessionID;
	tmp_Character->dwAction = 0;
	tmp_Character->byDirection = 1;
	tmp_Character->byMoveDirection = 1;
	tmp_Character->shX = (rand() % 6300) + 20;
	tmp_Character->shY = (rand() % 6300) + 70;
	tmp_Character->chHP = 100;
	tmp_Character->CurSector.iX = tmp_Character->shX / SECTOR_SIZE;
	tmp_Character->CurSector.iY = tmp_Character->shY / SECTOR_SIZE;
	tmp_Character->OldSector.iX = tmp_Character->shX / SECTOR_SIZE;
	tmp_Character->OldSector.iY = tmp_Character->shY / SECTOR_SIZE;
	g_CharacterMap.emplace(tmp_Character->dwSessionID, tmp_Character);

	g_Sector[tmp_Character->CurSector.iY][tmp_Character->CurSector.iX].push_front(tmp_Character);
	mpCreateMyCharacter(&sendPacket, tmp_Character->dwSessionID, tmp_Character->byDirection, 
		tmp_Character->shX, tmp_Character->shY, tmp_Character->chHP);
	SendPacket_Unicast(tmp_Session, &sendPacket);

	mpCreateOhterCharacter(&sendPacket, tmp_Character->dwSessionID, tmp_Character->byDirection,
		tmp_Character->shX, tmp_Character->shY, tmp_Character->chHP);
	SendPacket_Around(tmp_Session, &sendPacket, false);

	st_SECTOR_AROUND sectorAround;
	GetSectorAround(tmp_Character->CurSector.iX, tmp_Character->CurSector.iY, &sectorAround);

	for (int i = 0; i < 9; i++)
	{
		int SecX = sectorAround.Around[i].iX;
		int SecY = sectorAround.Around[i].iY;
		if ((SecX < 0 || SecY < 0)||
			(SecX >= dfSECTOR_MAX_X || SecY >= dfSECTOR_MAX_Y) )
		{
			continue;
		}
		std::list<st_CHARACTER*>::iterator iter = g_Sector[SecY][SecX].begin();

		for (; iter != g_Sector[SecY][SecX].end(); iter++)
		{
			if ((*iter)->dwSessionID == tmp_Session->dwSessionID) continue;
			mpCreateOhterCharacter(&sendPacket, (*iter)->dwSessionID, (*iter)->byDirection, (*iter)->shX,
				(*iter)->shY, (*iter)->chHP);
			SendPacket_Unicast(tmp_Session, &sendPacket);
		}
	}
}

void netProc_Recv(st_SESSION* session)
{
	PRO_BEGIN("NETPROCRECV");
	int ret_recv = 0;
	ret_recv = recv(session->Socket,
		session->RecvQ.GetRearBufferPtr(),
		session->RecvQ.DirectEnqueueSize()
		, 0);

	if (ret_recv < 0)
	{
		int err = WSAGetLastError();

		if (err == WSAEWOULDBLOCK)
		{
			return;
		}

		if (err != WSAECONNRESET)
		{
			_LOG(dfLOG_LEVEL_ERROR, L"NETPROC > RECV ERR : %d", err);
		}

		DeleteCharacter(session);
		return;
	}

	if (ret_recv == 0)
	{
		// FIN 패킷 도착 (정상 종료)
		DeleteCharacter(session);
		return;
	}

	session->RecvQ.MoveRear(ret_recv);

	while (1)
	{
		recvPacket.Clear();
		if (session->RecvQ.getUseSize() < sizeof(PACKET_HEADER))
		{
			break;
		}

		PACKET_HEADER tmp_header;
		session->RecvQ.Peek((char*)&tmp_header, sizeof(PACKET_HEADER));
		if (tmp_header.byCode != 0x89)
		{
			// 이상한 클라이언트 DEL CHARACTER
			DeleteCharacter(session);
			_LOG(dfLOG_LEVEL_ERROR, L"NETPROCRECV > HEADERCODE ERR");
			break;
		}

		if (session->RecvQ.getUseSize() < tmp_header.bySize + sizeof(PACKET_HEADER))
		{
			_LOG(dfLOG_LEVEL_ERROR, L"NETPROCRECV > USESIZE ERR %d",tmp_header.bySize);
			break;
		}

		session->dwLastRecvTime = dwCurrentTick;

		session->RecvQ.MoveFront(sizeof(PACKET_HEADER));

		session->RecvQ.Dequeue((char*)recvPacket.GetBufferPtr(), tmp_header.bySize);
		recvPacket.MoveWritePos(tmp_header.bySize);



		if (PacketProc(session, tmp_header.byType, &recvPacket) == false)
		{
			return;
		}

	}
	PRO_END("NETPROCRECV");

}

void netProc_Send(st_SESSION* session)
{
	PRO_BEGIN("NETPROSEND");
	CRingBuffer* temp_send = &session->SendQ;
	int sendSize = send(session->Socket,
		(const char*)temp_send->GetFrontBufferPtr(),
		temp_send->DirectDequeueSize(),
		0);

	if (sendSize == SOCKET_ERROR)
	{
		int err = WSAGetLastError();
		if (err == WSAEWOULDBLOCK)
		{
			return;
		}
		DeleteCharacter(session);
		return;
	}

	temp_send->MoveFront(sendSize);

	PRO_END("NETPROSEND");

}

void netIOProcess()
{

	timeval t_val = { 0,0 };
	size_t j = 0;
	_LOG(dfLOG_LEVEL_SYSTEM, L"SET INIT");
	for (int i = 0; i < MAX_SET; i++)
	{
		FD_ZERO(&wset[i]);
		FD_ZERO(&rset[i]);
		if (originalrset[i].fd_count == 0)
		{
			continue;
		}
		rset[i] = originalrset[i];

		for (; j < g_wsetVector.size(); j++)
		{
			if (wset[i].fd_count < 64)
			{
				FD_SET(g_wsetVector[j]->Socket, &wset[i]);
			}
			else
			{
				break;
			}
		}
	}

	PRO_BEGIN("SELECET");

	g_wsetVector.clear();

	for (int i = 0; i < MAX_SET; i++)
	{
		if (rset[i].fd_count == 0 && wset[i].fd_count == 0)
		{
			continue;
		}
		_LOG(dfLOG_LEVEL_SYSTEM, L"SELECT");
		int retVal = select(0, &rset[i], &wset[i], NULL, &t_val);
		if (retVal == SOCKET_ERROR)
		{
			int errCode = WSAGetLastError();
			if (errCode == WSAEWOULDBLOCK)
			{

			}
			else
			{
				// 오류
				_LOG(dfLOG_LEVEL_ERROR, L"NETIOPROCESS > SELECT ERR : %d", errCode);
				return;
			}
		}

		if (retVal > 0)
		{
			if (rset[i].fd_count > 0) {
				for (int j = 0; j < rset[i].fd_count; j++)
				{
					auto it = g_SessionMap.find(rset[i].fd_array[j]);
					if (it != g_SessionMap.end())
					{
						_LOG(dfLOG_LEVEL_SYSTEM, L"NETPROC_RECV");
						netProc_Recv(it->second);
					}
					else
					{
						_LOG(dfLOG_LEVEL_SYSTEM, L"NETPROC_ACCEPT");
						netProc_Accept();
					}
				}
			}

			_LOG(dfLOG_LEVEL_SYSTEM, L"RE WSET");

			if (wset[i].fd_count > 0)
			{
				for (int j = 0; j < wset[i].fd_count; j++)
				{
					auto it = g_SessionMap.find(wset[i].fd_array[j]);
					if (it != g_SessionMap.end())
					{
						netProc_Send(it->second);
					}
				}
			}
		}
	}
	PRO_END("SELECET");


	if (del_flag == true)
	{
		_LOG(dfLOG_LEVEL_SYSTEM, L"NETPROC_DEL");
		std::list<st_SESSION*>::iterator iter = del_list.begin();
		for (; iter != del_list.end(); iter++)
		{

			st_SESSION* target_session = (*iter);

			g_wsetVector.erase(
				std::remove(g_wsetVector.begin(), g_wsetVector.end(), target_session),
				g_wsetVector.end()
			);


			int targetID = target_session->dwSessionID;
			int SetNum = target_session->SetNum;

			auto char_iter = g_CharacterMap.find(targetID);
			if (char_iter != g_CharacterMap.end())
			{
				st_CHARACTER* target_char = char_iter->second;
				int secX = target_char->CurSector.iX;
				int secY = target_char->CurSector.iY;

				if (secX > dfSECTOR_MAX_X || secX < 0 ||
					secY > dfSECTOR_MAX_Y || secY < 0)
				{
					_LOG(dfLOG_LEVEL_ERROR, L"NETPROC_DEL_SECTOR");
				}

				g_CharacterMap.erase(char_iter);
				g_Sector[secY][secX].remove(target_char);

				characterPool.Free(target_char);

				FD_CLR(target_session->Socket, &originalrset[SetNum]);
				closesocket(target_session->Socket);
				g_SessionMap.erase(target_session->Socket);
				sessionPool.Free(target_session);
			}
			else
			{
				_LOG(dfLOG_LEVEL_ERROR, L"NETPROC_DEL_ELSE");
			}
		}

		del_list.clear();
		del_flag = false;
	}


}

void SendPacket_Around(st_SESSION* pSession, CPacket* pPacket, bool bSendMe)
{

	int sessionID = pSession->dwSessionID;

	auto it = g_CharacterMap.find(sessionID);
	if (it == g_CharacterMap.end()) return;

	st_CHARACTER* tmpCharacter = it->second;

	int centerSectorX = tmpCharacter->CurSector.iX;
	int centerSectorY = tmpCharacter->CurSector.iY;

	st_SECTOR_AROUND tmpAround;
	GetSectorAround(centerSectorX, centerSectorY, &tmpAround);

	for (int i = 0; i < 9; i++)
	{
		int SecX = tmpAround.Around[i].iX;
		int SecY = tmpAround.Around[i].iY;

		if (SecX < 0 || SecX >= dfSECTOR_MAX_X ||
			SecY < 0 || SecY >= dfSECTOR_MAX_Y)
			continue;

		std::list<st_CHARACTER*>::iterator iter = g_Sector[SecY][SecX].begin();
		if (bSendMe == true) {
			for (; iter != g_Sector[SecY][SecX].end(); iter++)
			{
				(*iter)->pSession->SendQ.Enqueue((const char*)pPacket->GetBufferPtr(), pPacket->GetDataSize());
			}
		}
		else
		{
			for (; iter != g_Sector[SecY][SecX].end(); iter++)
			{
				if ((*iter)->dwSessionID == sessionID) continue;
				(*iter)->pSession->SendQ.Enqueue((const char*)pPacket->GetBufferPtr(), pPacket->GetDataSize());
			}
		}
	}

	
}

void SendPacket_Unicast(st_SESSION* pSession, CPacket* pPacket)
{
	pSession->SendQ.Enqueue((const char*)pPacket->GetBufferPtr(), pPacket->GetDataSize());
}

void SendPacket_SectorOne(int iSectorX, int iSectorY, CPacket* pPacket, st_SESSION* pExceptSession)
{
	std::list<st_CHARACTER*>::iterator iter = g_Sector[iSectorY][iSectorX].begin();

	for (; iter != g_Sector[iSectorY][iSectorX].end(); iter++)
	{
		st_SESSION* tmp_char = (*iter)->pSession;
		tmp_char->SendQ.Enqueue((const char*)pPacket->GetBufferPtr(), pPacket->GetDataSize());
	}

}

void SectorLog()
{
	int sectorUserSum = 0;

	for (int i = 0; i < dfSECTOR_MAX_Y; i++)
	{
		for (int j = 0; j < dfSECTOR_MAX_X; j++)
		{
			sectorUserSum += g_Sector[i][j].size();
		}
	}

	if (sectorUserSum != characterPool.GetUseCount())
	{
		_LOG(dfLOG_LEVEL_ERROR, L"UPDATE > NOT EQUAL SECTOR, CHARACTER");
	}
}

void Log(WCHAR* szString, int LogLevel)
{
	wprintf(L"%s \n", szString);
}

void GetSectorAround(int iSectorX, int iSectorY, st_SECTOR_AROUND* pSectorAround)
{
	int cnt = 0;
	for (int i = iSectorY - 1; i <= iSectorY + 1; i++)
	{
		for (int j = iSectorX - 1; j <= iSectorX + 1; j++)
		{
			pSectorAround->Around[cnt].iX = j;
			pSectorAround->Around[cnt].iY = i;
			cnt++;
		}
	}
}

bool PacketProc(st_SESSION* session, unsigned char type, CPacket* packet)
{
	CAutoClear auto_pkt(packet);
	switch (type)
	{
	case dfPACKET_CS_MOVE_START:
	{
		return netPacket_MoveStart(session, packet);
		break;
	}
	case dfPACKET_CS_MOVE_STOP:
	{
		return netPacket_MoveStop(session, packet);
		break;
	}
	case dfPACKET_CS_ATTACK1:
	{
		return netPacket_Attack1(session, packet);
		break;
	}
	case dfPACKET_CS_ATTACK2:
	{
		return netPacket_Attack2(session, packet);
		break;
	}
	case dfPACKET_CS_ATTACK3:
	{
		return netPacket_Attack3(session, packet);
		break;
	}
	case dfPACKET_CS_ECHO:
		return netPacket_Echo(session, packet);
		break;
	default:
		return false;
	}
}

void DeleteCharacter(st_SESSION* session)
{
	if (session->bDeletePending == true)
	{
		/*_LOG(dfLOG_LEVEL_ERROR,
			L"DELETECHAR SKIPPED : id=%d, ptr=%p", session->dwSessionID, session);*/
		return;
	}

	session->bDeletePending = true;
	mpDeleteCharacter(&sendPacket, session->dwSessionID);
	SendPacket_Around(session, &sendPacket, false);                  
	del_list.push_back(session);
	del_flag = true;
}

bool CharacterMoveCheck(short X, short Y)
{
	if (X < 0 || X >(dfRANGE_MOVE_RIGHT - 1) ||
		Y < 0 || Y >(dfRANGE_MOVE_BOTTOM - 1))
	{
		return false;
	}
	return true;
}
