#ifndef _COBRA_MISC_H_
#define _COBRA_MISC_H_

#include <cassert>
#include <math.h>
#include <stdarg.h>

//----------------------------------------------------------------------------
//  some random number functions.
//----------------------------------------------------------------------------

//returns a random integer between x and y
inline int   RandInt(int x,int y)
{
  assert(y>=x && "<RandInt>: y is less than x");
  return rand()%(y-x+1)+x;
}

//returns a random double between zero and 1
inline double RandFloat()      {return ((rand())/(RAND_MAX+1.0));}

inline double RandInRange(double x, double y)
{
  return x + RandFloat()*(y-x);
}

//returns a random bool
inline bool   RandBool()
{
  if (RandFloat() > 0.5)
	  return true;
  else
	  return false;
}

//returns a random double in the range -1 < n < 1
inline double RandomClamped()    {return RandFloat() - RandFloat();}


//returns a random number with a normal distribution. See method at
//http://www.taygeta.com/random/gaussian.html
inline double RandGaussian(double mean = 0.0, double standard_deviation = 1.0)
{				        
	double x1, x2, w, y1;
	static double y2;
	static int use_last = 0;

	if (use_last)		        /* use value from previous call */
	{
		y1 = y2;
		use_last = 0;
	}
	else
	{
		do 
    {
			x1 = 2.0 * RandFloat() - 1.0;
			x2 = 2.0 * RandFloat() - 1.0;
			w = x1 * x1 + x2 * x2;
		}
    while ( w >= 1.0 );

		w = sqrt( (-2.0 * log( w ) ) / w );
		y1 = x1 * w;
		y2 = x2 * w;
		use_last = 1;
	}

	return( mean + y1 * standard_deviation );
}

//----------------------------------------------------------------------------
//  string functions.
//----------------------------------------------------------------------------
/**
 * fmtStr << useless !!
 *
 * Example:
 *	static char l1[64];
 * 	fmtStr(l1, "%d fishes, dt: %d / %d", mFishes.size(), mSettings.minDt, dt);
 *  mLabel1->setCaption(l1);
 *
 * lol is the same as sprintf after I'd rewirtten it ... '
 *
 */
void fmtStr(char *targetStr, const char *szFormat, ...)
{
	va_list Arg;
	va_start(Arg,szFormat);
	vsprintf(targetStr, szFormat, Arg);
	va_end(Arg);

}


#endif
