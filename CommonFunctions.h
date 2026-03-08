//-------------------------------------------------------------------------------------------
#ifndef __ALPHA_COMMONFUNCTIONS_H
#define __ALPHA_COMMONFUNCTIONS_H
//-------------------------------------------------------------------------------------------

#include "CommonTypes.h"

#include <QString>

//-------------------------------------------------------------------------------------------

bool isEqual(tfloat32 a,tfloat32 b,double maxRelativeError = 0.00001,double maxAbsoluteError = 1.0e-6);
bool isEqual(tfloat64 a,tfloat64 b,double maxRelativeError = 0.00001,double maxAbsoluteError = 1.0e-6);
int roundFloat(tfloat64 number);
QString qStringExtendedNumber(tint num,tint noDigits);

//-------------------------------------------------------------------------------------------

tfloat32 degreesToRadians(const tfloat32& angleDegs);
tfloat64 degreesToRadians(const tfloat64& angleDegs);
tfloat32 radiansToDegrees(const tfloat32& angleRads);
tfloat64 radiansToDegrees(const tfloat64& angleRads);

//-------------------------------------------------------------------------------------------

tfloat32 clampToGLTextureCoordinates(const tfloat32& a,const tfloat32& xLower,const tfloat32& xUpper);
tfloat32 unclampFromGLTextureCoordinates(const tfloat32& a,const tfloat32& xLower,const tfloat32& xUpper);

//-------------------------------------------------------------------------------------------
#endif
//-------------------------------------------------------------------------------------------
