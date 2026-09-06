#pragma warning(disable:4996)

#include <stdio.h>
#include <windows.h>
#include <tchar.h>
#include "profiler.h"

#define MAX_INDEX 50

struct PROFILE_SAMPLE
{
	bool lFlag;
	char szName[64];

	LARGE_INTEGER lStartTime;

	__int64 iTotalTime;
	__int64 iMin[2];
	__int64 iMax[2];

	__int64 iCall;
};

PROFILE_SAMPLE g_profile[MAX_INDEX];
static size_t index_count;

void ProfileBegin(const char* szName)
{
	LARGE_INTEGER Start;
	int index = -1;

	for (int i = 0; i < MAX_INDEX; i++)
	{
		if (strcmp(g_profile[i].szName, szName) == 0)
		{
			index = i;
			break;
		}
	}

	if (index != -1)
	{
		g_profile[index].lFlag = true;
		QueryPerformanceCounter(&Start);
		g_profile[index].lStartTime = Start;

	}
	else
	{
		if (index_count == MAX_INDEX - 1)
		{
			//full
			return;
		}
		g_profile[index_count].iMin[0] = LLONG_MAX;
		g_profile[index_count].iMin[1] = LLONG_MAX;

		strcpy(g_profile[index_count].szName, szName);
		g_profile[index_count].lFlag = true;

		index_count++;

		QueryPerformanceCounter(&Start);
		g_profile[index_count - 1].lStartTime = Start;
	}

}

void ProfileEnd(const char* szName)
{
	LARGE_INTEGER End;
	QueryPerformanceCounter(&End);

	int index = -1;
	LARGE_INTEGER time;

	for (int i = 0; i < index_count; i++)
	{
		if (strcmp(g_profile[i].szName, szName) == 0)
		{
			index = i;
			break;
		}
	}

	if (index != -1 && g_profile[index].lFlag == true) {

		g_profile[index].iCall++;
		time.QuadPart = (End.QuadPart - g_profile[index].lStartTime.QuadPart);

		g_profile[index].iTotalTime += time.QuadPart;

		if (g_profile[index].iMin[0] > time.QuadPart)
		{
			g_profile[index].iMin[1] = g_profile[index].iMin[0];
			g_profile[index].iMin[0] = time.QuadPart;
		}
		else if (g_profile[index].iMin[1] > time.QuadPart)
		{
			g_profile[index].iMin[1] = time.QuadPart;
		}

		if (g_profile[index].iMax[0] < time.QuadPart)
		{
			g_profile[index].iMax[1] = g_profile[index].iMax[0];
			g_profile[index].iMax[0] = time.QuadPart;
		}
		else if (g_profile[index].iMax[1] < time.QuadPart)
		{
			g_profile[index].iMax[1] = time.QuadPart;
		}

		g_profile[index].lFlag = false;
	}
	else
	{
		if (index == -1)
		{
			// 없는 index
			return;
		}
		else
		{
			// begin 안됨
			return;
		}
	}
}

void ProfileDataOutText(const char* szFileName)
{
	LARGE_INTEGER freq;
	QueryPerformanceFrequency(&freq);

	double average;


	FILE* fp = fopen(szFileName, "wt");

	fprintf(fp, "     Name     |     Average     |     Min     |     Max     |     Call     \n");
	fprintf(fp, "---------------------------------------------------------------------------\n");

	for (int i = 0; i < index_count; i++)
	{
		g_profile[i].iTotalTime -= g_profile[i].iMin[0] + g_profile[i].iMin[1] + g_profile[i].iMax[0] + g_profile[i].iMax[1];
		g_profile[i].iCall -= 4;
		average = (((double)g_profile[i].iTotalTime * 1000000.0) / freq.QuadPart) / g_profile[i].iCall;

		fprintf(fp, "%s | %.4f | %.4f | %.4f | %lld\n",
			g_profile[i].szName,
			average,
			((double)g_profile[i].iMin[0] * 1000000.0) / freq.QuadPart,
			((double)g_profile[i].iMax[0] * 1000000.0) / freq.QuadPart,
			g_profile[i].iCall
		);
	}
	fprintf(fp, "---------------------------------------------------------------------------");

	fclose(fp);
}

void ProfileReset(void)
{
	for (int i = 0; i < index_count; i++)
	{
		g_profile[i].iCall = 0;
		g_profile[i].iTotalTime = 0.0;
		g_profile[i].iMax[0] = 0.0;
		g_profile[i].iMax[1] = 0.0;
		g_profile[i].iMin[0] = 0.0;
		g_profile[i].iMin[1] = 0.0;
	}
}
