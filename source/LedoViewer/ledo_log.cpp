#include "stdafx.h"
#include <stdio.h>
#include <stdlib.h>
#include <cstring>
#include "ledo_log.h"

#ifdef __cplusplus
extern "C" {
#endif

static char buffer[2048];
static CRITICAL_SECTION lock;

static unsigned int level = LE_INFO | LE_WARN | LE_ERROR;
static unsigned char initflag = 0;

int __api_log_Init(const char* file)
{
    if (initflag)return 0;
    
	InitializeCriticalSection(&lock);
    initflag = 1;
    
	(void)file;
	return 0;
}

void __api_log_MsgTrace(const char* format, ...)
{
    if (!initflag || LE_TRACE != (level & LE_TRACE))
    {
        return;
    }
    
	int len = 0;
    int offset = 0;
	char* buffer = (char*)malloc(2048);
	SYSTEMTIME curTimeStamp;
	FILE* fp = NULL;
    DWORD taskId = GetCurrentThreadId();

	if (!buffer)
	{
		return;
	}

	memset(buffer, 0, 2048);

	GetLocalTime(&curTimeStamp);
	offset = _snprintf(buffer, 2046, "[%04d-%02d-%02d %02d:%02d:%02d][TRACE][%ld]:",
		curTimeStamp.wYear, curTimeStamp.wMonth, curTimeStamp.wDay,
		curTimeStamp.wHour, curTimeStamp.wMinute, curTimeStamp.wSecond, taskId);
	if (offset <= 0 || 2046 == offset)
	{
		free(buffer);
		return;
	}

	len += offset;

	va_list marker;
    va_start(marker, format);

	offset = vsprintf(buffer + offset, format, marker);
    //offset = _snprintf(buffer + offset, 2046 - len, format, marker);
	//if (offset <= 0 || 2046 - len == offset)
	if (offset <= 0)
	{
		free(buffer);
		return;
	}

    va_end(marker);

	len += offset;
    buffer[len] = '\n';
    buffer[len + 1] = '\0';

	EnterCriticalSection(&lock);
	fp = fopen("./message.log", "a+");
	if (!fp)
	{
		goto back;
	}

	(void)fwrite(buffer, len + 1, 1, fp);
	fclose(fp);

back:
	LeaveCriticalSection(&lock);
	free(buffer);

	return;
}

void __api_log_MsgDebug(const char* format, ...)
{
    if (!initflag || LE_DEBUG != (level & LE_DEBUG))
    {
        return;
    }
    
	int len = 0;
    int offset = 0;
	char* buffer = (char*)malloc(2048);
	SYSTEMTIME curTimeStamp;
	FILE* fp = NULL;
    DWORD taskId = GetCurrentThreadId();
    
	if (!buffer)
	{
		return;
	}

	memset(buffer, 0, 2048);

	GetLocalTime(&curTimeStamp);
	offset = _snprintf(buffer, 2046, "[%04d-%02d-%02d %02d:%02d:%02d][DEBUG][%ld]:",
		curTimeStamp.wYear, curTimeStamp.wMonth, curTimeStamp.wDay,
		curTimeStamp.wHour, curTimeStamp.wMinute, curTimeStamp.wSecond, taskId);
	if (offset <= 0 || 2046 == offset)
	{
		free(buffer);
		return;
	}

	len += offset;

	va_list marker;
    va_start(marker, format);

	offset = vsprintf(buffer + offset, format, marker);
    //offset = _snprintf(buffer + offset, 2046 - len, format, marker);
	//if (offset <= 0 || 2046 - len == offset)
	if (offset <= 0)
	{
		free(buffer);
		return;
	}

    va_end(marker);

	len += offset;
    buffer[len] = '\n';
    buffer[len + 1] = '\0';

	EnterCriticalSection(&lock);
	fp = fopen("./message.log", "a+");
	if (!fp)
	{
		goto back;
	}

	(void)fwrite(buffer, len + 1, 1, fp);
	fclose(fp);

back:
	LeaveCriticalSection(&lock);
	free(buffer);

	return;
}

void __api_log_MsgInfo(const char* format, ...)
{
    if (!initflag || LE_INFO != (level & LE_INFO))
    {
        return;
    }
    
	int len = 0;
    int offset = 0;
	char* buffer = (char*)malloc(2048);
	SYSTEMTIME curTimeStamp;
	FILE* fp = NULL;
    DWORD taskId = GetCurrentThreadId();

	if (!buffer)
	{
		return;
	}

	memset(buffer, 0, 2048);

	GetLocalTime(&curTimeStamp);
	offset = _snprintf(buffer, 2046, "[%04d-%02d-%02d %02d:%02d:%02d][INFO][%ld]:",
		curTimeStamp.wYear, curTimeStamp.wMonth, curTimeStamp.wDay,
		curTimeStamp.wHour, curTimeStamp.wMinute, curTimeStamp.wSecond, taskId);
	if (offset <= 0 || 2046 == offset)
	{
		free(buffer);
		return;
	}

	len += offset;

	va_list marker;
    va_start(marker, format);

	offset = vsprintf(buffer + offset, format, marker);
    //offset = _snprintf(buffer + offset, 2046 - len, format, marker);
	//if (offset <= 0 || 2046 - len == offset)
	if (offset <= 0)
	{
		free(buffer);
		return;
	}

    va_end(marker);

	len += offset;
    buffer[len] = '\n';
    buffer[len + 1] = '\0';

	EnterCriticalSection(&lock);
	fp = fopen("./message.log", "a+");
	if (!fp)
	{
		goto back;
	}

	(void)fwrite(buffer, len + 1, 1, fp);
	fclose(fp);

back:
	LeaveCriticalSection(&lock);
	free(buffer);

	return;
}

void __api_log_MsgWarn(const char* format, ...)
{
    if (!initflag || LE_WARN != (level & LE_WARN))
    {
        return;
    }
    
	int len = 0;
    int offset = 0;
	char* buffer = (char*)malloc(2048);
	SYSTEMTIME curTimeStamp;
	FILE* fp = NULL;
    DWORD taskId = GetCurrentThreadId();
    
	if (!buffer)
	{
		return;
	}

	memset(buffer, 0, 2048);

	GetLocalTime(&curTimeStamp);
	offset = _snprintf(buffer, 2046, "[%04d-%02d-%02d %02d:%02d:%02d][WARN][%ld]:",
		curTimeStamp.wYear, curTimeStamp.wMonth, curTimeStamp.wDay,
		curTimeStamp.wHour, curTimeStamp.wMinute, curTimeStamp.wSecond, taskId);
	if (offset <= 0 || 2046 == offset)
	{
		free(buffer);
		return;
	}

	len += offset;

	va_list marker;
    va_start(marker, format);

	offset = vsprintf(buffer + offset, format, marker);
    //offset = _snprintf(buffer + offset, 2046 - len, format, marker);
	//if (offset <= 0 || 2046 - len == offset)
	if (offset <= 0)
	{
		free(buffer);
		return;
	}

    va_end(marker);

	len += offset;
    buffer[len] = '\n';
    buffer[len + 1] = '\0';

	EnterCriticalSection(&lock);
	fp = fopen("./message.log", "a+");
	if (!fp)
	{
		goto back;
	}

	(void)fwrite(buffer, len + 1, 1, fp);
	fclose(fp);

back:
	LeaveCriticalSection(&lock);
	free(buffer);

	return;
}

void __api_log_MsgError(const char* format, ...)
{
    if (!initflag || LE_ERROR != (level & LE_ERROR))
    {
        return;
    }
    
	int len = 0;
    int offset = 0;
	char* buffer = (char*)malloc(2048);
	SYSTEMTIME curTimeStamp;
	FILE* fp = NULL;
    DWORD taskId = GetCurrentThreadId();
    
	if (!buffer)
	{
		return;
	}

	memset(buffer, 0, 2048);

	GetLocalTime(&curTimeStamp);
	offset = _snprintf(buffer, 2046, "[%04d-%02d-%02d %02d:%02d:%02d][ERROR][%ld]:",
		curTimeStamp.wYear, curTimeStamp.wMonth, curTimeStamp.wDay,
		curTimeStamp.wHour, curTimeStamp.wMinute, curTimeStamp.wSecond, taskId);
	if (offset <= 0 || 2046 == offset)
	{
		free(buffer);
		return;
	}

	len += offset;

	va_list marker;
    va_start(marker, format);

	offset = vsprintf(buffer + offset, format, marker);
    //offset = _snprintf(buffer + offset, 2046 - len, format, marker);
	//if (offset <= 0 || 2046 - len == offset)
	if (offset <= 0)
	{
		free(buffer);
		return;
	}

    va_end(marker);

	len += offset;
    buffer[len] = '\n';
    buffer[len + 1] = '\0';

	EnterCriticalSection(&lock);
	fp = fopen("./message.log", "a+");
	if (!fp)
	{
		goto back;
	}

	(void)fwrite(buffer, len + 1, 1, fp);
	fclose(fp);

back:
	LeaveCriticalSection(&lock);
	free(buffer);

	return;
}

void __api_log_MsgDebug_default(const char* format, ...)
{
    return;
}

void __api_log_SetLevel(LE_E lev, unsigned char status)
{
    if (status)
    {
        level |= lev;
        return;
    }

    level &= (~lev);
    return;
}

unsigned char __api_log_GetLevel(LE_E lev)
{
    if (lev == (lev & level))
    {
        return 1;
    }

    return 0;
}

#ifdef __cplusplus
}
#endif