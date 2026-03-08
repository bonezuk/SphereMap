#include "CommonFunctions.h"

//-------------------------------------------------------------------------------------------

bool isEqual(tfloat32 a,tfloat32 b,double maxRelativeError,double maxAbsoluteError)
{
	if(::fabs(a - b) < maxAbsoluteError)
	{
		return true;
	}
	else
	{
		double relativeError;
		
		if(::fabs(b) > ::fabs(a))
		{
			relativeError = ::fabs((a - b) / b);
		}
		else
		{
			relativeError = ::fabs((a - b) / a);
		}
		return (relativeError <= maxRelativeError) ? true : false;
	}	
}

//-------------------------------------------------------------------------------------------

bool isEqual(tfloat64 a,tfloat64 b,double maxRelativeError,double maxAbsoluteError)
{
    if(::fabs(a - b) < maxAbsoluteError)
	{
		return true;
	}
	else
	{
		double relativeError;
		
        if(::fabs(b) > ::fabs(a))
		{
            relativeError = ::fabs((a - b) / b);
		}
		else
		{
            relativeError = ::fabs((a - b) / a);
		}
		return (relativeError <= maxRelativeError) ? true : false;
	}	
}

//-------------------------------------------------------------------------------------------

int roundFloat(tfloat64 number)
{
    return (number >= 0) ? static_cast<int>(number + 0.5) : static_cast<int>(number - 0.5);
}

//-------------------------------------------------------------------------------------------

QString qStringExtendedNumber(tint num,tint noDigits)
{
	QString str = QString::number(num);
    if(str.length() < noDigits)
	{
		tint noZero = noDigits - str.length();
        if(num < 0)
        {
            noZero++;
        }

		QString extZero;
		
        for(tint i=0;i<noZero;i++)
		{
			extZero += "0";
		}
		
		if(num < 0)
		{
			str = "-" + extZero + str.mid(1);
		}
		else
		{
			str = extZero + str;
		}
	}
	return str;
}

//-------------------------------------------------------------------------------------------

tfloat32 degreesToRadians(const tfloat32& angleDegs)
{
	return (angleDegs * c_PIf) / 180.0f;
}

//-------------------------------------------------------------------------------------------

tfloat64 degreesToRadians(const tfloat64& angleDegs)
{
	return (angleDegs * c_PId) / 180.0;
}

//-------------------------------------------------------------------------------------------

tfloat32 radiansToDegrees(const tfloat32& angleRads)
{
	return (angleRads * 180.0f) / c_PIf;
}

//-------------------------------------------------------------------------------------------

tfloat64 radiansToDegrees(const tfloat64& angleRads)
{
	return (angleRads * 180.0) / c_PId;
}

//-------------------------------------------------------------------------------------------

tfloat32 clampToGLTextureCoordinates(const tfloat32& a,const tfloat32& xLower,const tfloat32& xUpper)
{
	return (a - xLower) / (xUpper - xLower);
}

//-------------------------------------------------------------------------------------------

tfloat32 unclampFromGLTextureCoordinates(const tfloat32& a,const tfloat32& xLower,const tfloat32& xUpper)
{
	return xLower + (a * (xUpper - xLower));
}

//-------------------------------------------------------------------------------------------
