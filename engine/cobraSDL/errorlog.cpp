/**************************************
*                                     *
*   Jeff Molofee's Basecode Example   *
*   SDL porting by Fabio Franchello   *
*          nehe.gamedev.net           *
*                2001                 *
*                                     *
***************************************
*                                     *
*   Basic Error Handling Routines:    *
*                                     *
*   InitErrorLog() Inits The Logging  *
*   CloseErrorLog() Stops It          *
*   Log() Is The Logging Funtion,     *
*   It Works Exactly Like printf()    *
*                                     *
**************************************/


// Includes
//#ifdef WIN32										// If We're under MSVC
//#include <windows.h>								// We Need The Windows Header
//#else												// Otherwhise
#include <stdio.h>									// We Need The Standard IO Header
#include <stdlib.h>									// The Standard Library Header
#include <stdarg.h>									// And The Standard Argument Header For va_list
//#endif												// Then

#include "cobraglobals.h"
#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
#else
	#include <SDL2/SDL.h>
#endif
#include "errorlog.h"

// Globals
static FILE *ErrorLog;								// The File For Error Logging


// Code
int Log(const char *szFormat, ...)						// Add A Line To The Log
{
	char targetStr[512];
	va_list Arg;									// We're Using The Same As The printf() Family, A va_list
													// To Substitute The Tokens Like %s With Their Value In The Output
	va_start(Arg,szFormat);							// We Start The List
	vsprintf(targetStr, szFormat, Arg);
	va_end(Arg);									// We End The List

	if(ErrorLog)									// If The Log Is Open
	{
		fprintf(ErrorLog, "%s", targetStr);			// We Use vprintf To Perform Substituctions
		fflush(ErrorLog);							// And Ensure The Line Is Written, The Log Must Be Quick
	}

	SDL_Log("%s", targetStr);

	return 0;										// And Return A Ok
}



bool InitErrorLog(const char* log_file, const char* app_name, const char* app_version)								// Initializes Error Logging
{
	if(!(ErrorLog = fopen(log_file, "w")))			// If We Can't Open LOG_FILE For Writing
	{
		perror("Can't init Logfile!\n" );			// Report With perror() (Standard + Explains Cause Of The Error) 
		//NO way ! exit(1);									// And Exit, This Is Critical, We Want Logging
	}

	Log("%s V%s -- Log Init...\n\n", 
		app_name, app_version);						// We Print The Name Of The App In The Log

	return true;									// Otherwhise Return TRUE (Everything Went OK)
}

void CloseErrorLog(void)							// Closes Error Logging
{
	Log("\n-- Closing Log...\n");					// Print The End Mark

	if(ErrorLog)									// If The File Is Open
	{
		fclose(ErrorLog);							// Close It
	}

	return;											// And Return, Quite Plain Huh? :)
}

