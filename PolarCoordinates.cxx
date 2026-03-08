#include "PolarCoordinates.h"

//-------------------------------------------------------------------------------------------
namespace blackbeard
{
//-------------------------------------------------------------------------------------------

PolarCoordinates::PolarCoordinates() : QVector2D(0.0f, 0.0f)
{}

//-------------------------------------------------------------------------------------------

PolarCoordinates::PolarCoordinates(tfloat32 longitudeA,tfloat32 latitudeA,bool asDegrees) : QVector2D()
{
	if(asDegrees)
	{
		setLongitudeInDegrees(longitudeA);
		setLatitudeInDegrees(latitudeA);
	}
	else
	{
		setLongitude(longitudeA);
		setLatitude(latitudeA);
	}
}

//-------------------------------------------------------------------------------------------

PolarCoordinates::PolarCoordinates(const PolarCoordinates& rhs) : QVector2D()
{
	copy(rhs);
}

//-------------------------------------------------------------------------------------------

PolarCoordinates::PolarCoordinates(const QVector3D& xyzPoint) : QVector2D()
{
	fromXYZ(xyzPoint);
}

//-------------------------------------------------------------------------------------------

const PolarCoordinates& PolarCoordinates::operator = (const PolarCoordinates& rhs)
{
	if(this != &rhs)
	{
		copy(rhs);
	}
	return *this;
}

//-------------------------------------------------------------------------------------------

void PolarCoordinates::copy(const PolarCoordinates& rhs)
{
	setX(rhs.longitude());
	setY(rhs.latitude());
}

//-------------------------------------------------------------------------------------------

tfloat32 PolarCoordinates::longitude() const
{
	return toLongitudeRange(x());
}

//-------------------------------------------------------------------------------------------

tfloat32 PolarCoordinates::longitudeAsDegrees() const
{
	return radiansToDegrees(longitude());
}

//-------------------------------------------------------------------------------------------

tfloat32 PolarCoordinates::latitude() const
{
	return toLatitudeRange(y());
}

//-------------------------------------------------------------------------------------------

tfloat32 PolarCoordinates::latitudeAsDegrees() const
{
	return radiansToDegrees(latitude());
}

//-------------------------------------------------------------------------------------------
// [-180 , 0 , 180]
//-------------------------------------------------------------------------------------------

tfloat32 PolarCoordinates::toLongitudeRange(tfloat32 ang) const
{
	while(ang < -c_PIf)
	{
		ang += 2.0f * c_PIf;
	}
	while(ang > c_PIf)
	{
		ang -= 2.0f * c_PIf;
	}
	return ang;
}

//-------------------------------------------------------------------------------------------
// [-90 , 0 , 90]
//-------------------------------------------------------------------------------------------

tfloat32 PolarCoordinates::toLatitudeRange(tfloat32 ang) const
{
	tfloat32 x = toLongitudeRange(ang);
	
	if(x < (-c_PIf / 2.0f))
	{
		x = -x - c_PIf;
	}
	else if(x > (c_PIf / 2.0f))
	{
		x = -x + c_PIf;
	}
	return x;
}

//-------------------------------------------------------------------------------------------
		
void PolarCoordinates::setLongitude(tfloat32 longA)
{
	longA = toLongitudeRange(longA);
	setX(longA);
}

//-------------------------------------------------------------------------------------------

void PolarCoordinates::setLongitudeInDegrees(tfloat32 longA)
{
	setLongitude(degreesToRadians(longA));
}

//-------------------------------------------------------------------------------------------

void PolarCoordinates::setLatitude(tfloat32 latA)
{
	latA = toLatitudeRange(latA);
	setY(latA);
}

//-------------------------------------------------------------------------------------------

void PolarCoordinates::setLatitudeInDegrees(tfloat32 latA)
{
	setLatitude(degreesToRadians(latA));
}

//-------------------------------------------------------------------------------------------

QVector3D PolarCoordinates::toXYZ() const
{
	tfloat32 lonA,latA;
	
	lonA = longitude();
	latA = latitude();
	return QVector3D(::cosf(lonA) * ::cosf(latA), ::sinf(lonA) * ::cosf(latA), ::sinf(latA));
}

//-------------------------------------------------------------------------------------------

void PolarCoordinates::fromXYZ(const QVector3D& xyzPoint)
{
	QVector3D n = xyzPoint.normalized();
	setLatitude(::asinf(n.z()));
	
	tfloat32 lat = latitude();
	if(!isEqual(static_cast<tfloat32>(::fabs(lat)),static_cast<tfloat32>(c_PIf / 2.0f)))
	{
		tfloat32 aD = n.x() / ::cosf(lat);
		tfloat32 aLong = ::acosf(aD);
		if(n.y() < 0.0f)
		{
			setLongitude(-aLong);
		}
		else
		{
			setLongitude(aLong);
		}
	}
	else
	{
		setLongitude(0.0f);
	}
}

//-------------------------------------------------------------------------------------------
} // namespace blackbeard
//-------------------------------------------------------------------------------------------
