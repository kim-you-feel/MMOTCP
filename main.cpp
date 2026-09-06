#include "Network.h"
#include "StructSet.h"
#include <io.h>
#include <fcntl.h>
#include "profiler.h"
#include <conio.h>

int		g_iLogLevel = 2;
WCHAR	g_szLogBuff[1024];
bool g_bShutdown = false;
double elapsedSinceLastLogic = 0.0;
double frameCheck = 0.0;
int frame = 0;
int loop = 0;

int packetCountArr[15];

int main()
{
	timeBeginPeriod(1);

	LoadData();
	netStartUP();


	LARGE_INTEGER frequency;
	LARGE_INTEGER prevTime;
	LARGE_INTEGER currTime;

	const double targetTickTimeSec = 0.04;
	int logcnt = 100;

	QueryPerformanceFrequency(&frequency);
	QueryPerformanceCounter(&prevTime);

	
	while (!g_bShutdown)
	{
		_LOG(dfLOG_LEVEL_SYSTEM, L"NETIO");
		netIOProcess();

		QueryPerformanceCounter(&currTime);

		elapsedSinceLastLogic += static_cast<double>(currTime.QuadPart - prevTime.QuadPart) / frequency.QuadPart;
		frameCheck += static_cast<double>(currTime.QuadPart - prevTime.QuadPart) / frequency.QuadPart;
		prevTime = currTime;


		if (elapsedSinceLastLogic >= targetTickTimeSec)
		{
			Update();
			frame += 1;
			elapsedSinceLastLogic = 0.0;
			//logcnt -= 2;
		}

		if (frameCheck >= 1.0)
		{
			int sumLog = 0;

			_LOG(dfLOG_LEVEL_ERROR, L"FRAME : %d", frame);
			frameCheck = 0.0;
			frame = 0;
		}

		if (_kbhit())
		{
			int ch = _getch(); // 입력된 키 값 읽기

			if (ch == 32)
			{
				ProfileDataOutText("Test.txt");
				ProfileReset();
			}
		}


		//if (logcnt == 0)
		//{
		//	/*_LOG(dfLOG_LEVEL_ERROR, L"MAIN > SESSION MAP SIZE : %d", g_SessionMap.size());
		//	_LOG(dfLOG_LEVEL_ERROR, L"MAIN > CHARACTHER MAP SIZE : %d", g_CharacterMap.size());*/
		//	logcnt = 100;
		//}

	}
	return 0;
}
