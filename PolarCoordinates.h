//-------------------------------------------------------------------------------------------
#ifndef __ALPHAWHITE_BLACKBEARD_POLARCOORDINATES_H
#define __ALPHAWHITE_BLACKBEARD_POLARCOORDINATES_H
//-------------------------------------------------------------------------------------------

#include <QVector2D>
#include <QVector3D>

#include "CommonFunctions.h"

//-------------------------------------------------------------------------------------------
namespace blackbeard
{
//-------------------------------------------------------------------------------------------

class PolarCoordinates : public QVector2D
{
	public:
		PolarCoordinates();
		PolarCoordinates(tfloat32 longitudeA,tfloat32 latitudeA,bool asDegrees = false);
		PolarCoordinates(const PolarCoordinates& rhs);
		PolarCoordinates(const QVector3D& xyzPoint);
		
		const PolarCoordinates& operator = (const PolarCoordinates& rhs);
		
		virtual tfloat32 longitude() const;
		virtual tfloat32 longitudeAsDegrees() const;
		virtual tfloat32 latitude() const;
		virtual tfloat32 latitudeAsDegrees() const;
		
		virtual void setLongitude(tfloat32 longA);
		virtual void setLongitudeInDegrees(tfloat32 longA);
		virtual void setLatitude(tfloat32 latA);
		virtual void setLatitudeInDegrees(tfloat32 latA);
		
		virtual QVector3D toXYZ() const;
		virtual void fromXYZ(const QVector3D& xyzPoint);
		
	private:
	
		virtual void copy(const PolarCoordinates& rhs);
		virtual tfloat32 toLongitudeRange(tfloat32 ang) const;
		virtual tfloat32 toLatitudeRange(tfloat32 ang) const;
};

//-------------------------------------------------------------------------------------------
} // namespace blackbeard
//-------------------------------------------------------------------------------------------
#endif
//-------------------------------------------------------------------------------------------

