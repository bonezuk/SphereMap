#include "MapProjection.h"

//-------------------------------------------------------------------------------------------
namespace blackbeard
{
//-------------------------------------------------------------------------------------------

MapProjection::MapProjection() : m_type(MapProjection::e_projectMollweide)
{}

//-------------------------------------------------------------------------------------------

MapProjection::MapProjection(Type t) : m_type(t)
{}

//-------------------------------------------------------------------------------------------

MapProjection::~MapProjection()
{}

//-------------------------------------------------------------------------------------------

MapProjection::Type MapProjection::type() const
{
	return m_type;
}

//-------------------------------------------------------------------------------------------

QVector2D MapProjection::toMap(const PolarCoordinates& polarCoordinates) const
{
	if(m_type == e_projectMollweide)
	{
		return toMapMollweide(polarCoordinates);
	}
	else
	{
		return toMapMercator(polarCoordinates);
	}
}

//-------------------------------------------------------------------------------------------

PolarCoordinates MapProjection::toSpherical(const QVector2D& mapCoordinates) const
{
	if(m_type == e_projectMollweide)
	{
		return toSphericalMollweide(mapCoordinates);
	}
	else
	{
		return toSphericalMercator(mapCoordinates);
	}
}

//-------------------------------------------------------------------------------------------

tfloat32 MapProjection::molProjFunction(tfloat32 x,tfloat32 y) const
{
	return (2.0f * x) + ::sinf(2.0f * x) - y;
}

//-------------------------------------------------------------------------------------------

tfloat32 MapProjection::molProFDerivative(tfloat32 x) const
{
	return 2.0f + (2.0f * ::cosf(2.0f * x));
}

//-------------------------------------------------------------------------------------------

tfloat32 MapProjection::iterateMolProj(tfloat32 x0,tfloat32 y) const
{
	return x0 - (molProjFunction(x0, y) / molProFDerivative(x0));
}

//-------------------------------------------------------------------------------------------

QVector2D MapProjection::toMapMollweide(const PolarCoordinates& polarCoordinates) const
{
	const tfloat32 xRange = static_cast<tfloat32>((2.0 * c_sqrtTwo_d) / c_PId);
	const tfloat32 yRange = static_cast<tfloat32>(c_sqrtTwo_d);
	const tfloat32 xUpper = static_cast<tfloat32>(2.0 * c_sqrtTwo_d);
	const tfloat32 yUpper = static_cast<tfloat32>(c_sqrtTwo_d);
	const tfloat32 c_tolerance = 0.0001f;
	tfloat32 theta,thetaPrev,yPhi;
	tfloat32 xC,yC;
	
	yPhi = c_PIf * ::sinf(polarCoordinates.latitude());
	theta = 0.0f;
	do
	{
		thetaPrev = theta;
		theta = iterateMolProj(thetaPrev, yPhi);
	} while(::fabs(thetaPrev - theta) > c_tolerance);
	
	xC = xRange * polarCoordinates.longitude() * ::cosf(theta);
	yC = yRange * ::sinf(theta);
	
	xC = clampToGLTextureCoordinates(xC, -xUpper, xUpper);
	yC = clampToGLTextureCoordinates(yC, -yUpper, yUpper);
	
	return QVector2D(xC,yC);
}

//-------------------------------------------------------------------------------------------

PolarCoordinates MapProjection::toSphericalMollweide(const QVector2D& mapCoordinates) const
{
	const tfloat32 xUpper = static_cast<tfloat32>(2.0 * c_sqrtTwo_d);
	const tfloat32 yUpper = static_cast<tfloat32>(c_sqrtTwo_d);
	tfloat32 xC,yC,theta;
	PolarCoordinates pCoords;
	
	xC = unclampFromGLTextureCoordinates(mapCoordinates.x(), -xUpper, xUpper);
	yC = unclampFromGLTextureCoordinates(mapCoordinates.y(), -yUpper, yUpper);
	
	theta = ::asinf(yC / c_sqrtTwo_f);
	
	pCoords.setLongitude((c_PIf * xC) / (xUpper * ::cosf(theta)));
	pCoords.setLatitude(::asinf(((2.0f * theta) + (::sinf(2.0f * theta))) / c_PIf));
	
	return pCoords;
}

//-------------------------------------------------------------------------------------------

tfloat32 MapProjection::mercatorLatToMap(const tfloat32& theta) const
{
	return ::logf(::tanf((c_PIf / 4.0f) + (theta / 2.0f)));
}

//-------------------------------------------------------------------------------------------
// https://www.usna.edu/Users/oceano/pguth/md_help/html/mapb0iem.htm

QVector2D MapProjection::toMapMercator(const PolarCoordinates& polarCoordinates) const
{
	const tfloat32 xUpper = static_cast<tfloat32>(c_PIf);
	const tfloat32 c_edgeMargin = 0.000001f;
	const tfloat32 c_yLowerLatitude = static_cast<tfloat32>(-c_PId / 2.0) + c_edgeMargin;
	const tfloat32 c_yUpperLatitude = static_cast<tfloat32>(c_PId / 2.0) - c_edgeMargin;
	tfloat32 yLower = mercatorLatToMap(c_yLowerLatitude);
	tfloat32 yUpper = mercatorLatToMap(c_yUpperLatitude);
	tfloat32 xC, yC, lat;

	lat = polarCoordinates.latitude();
	if(lat < c_yLowerLatitude)
	{
		lat = c_yLowerLatitude;
	}
	else if(lat > c_yUpperLatitude)
	{
		lat = c_yUpperLatitude;
	}

	xC = polarCoordinates.longitude();
	yC = mercatorLatToMap(lat);

	xC = clampToGLTextureCoordinates(xC, -xUpper, xUpper);
	yC = clampToGLTextureCoordinates(yC, yLower, yUpper);

	return QVector2D(xC, yC);
}

//-------------------------------------------------------------------------------------------

PolarCoordinates MapProjection::toSphericalMercator(const QVector2D& mapCoordinates) const
{
	const tfloat32 xUpper = static_cast<tfloat32>(c_PIf);
	const tfloat32 c_edgeMargin = 0.15f;
	const tfloat32 c_yLowerLatitude = static_cast<tfloat32>(-c_PId / 2.0) + c_edgeMargin;
	const tfloat32 c_yUpperLatitude = static_cast<tfloat32>(c_PId / 2.0) - c_edgeMargin;
	tfloat32 yLower = mercatorLatToMap(c_yLowerLatitude);
	tfloat32 yUpper = mercatorLatToMap(c_yUpperLatitude);
	tfloat32 xC, yC, theta;
	PolarCoordinates pCoords;

	xC = unclampFromGLTextureCoordinates(mapCoordinates.x(), -xUpper, xUpper);
	yC = unclampFromGLTextureCoordinates(mapCoordinates.y(), yLower, yUpper);

	theta = (c_PIf / 2.0f) - (2.0f * ::atanf(exp(-yC)));

	pCoords.setLongitude(xC);
	pCoords.setLatitude(theta);

	return pCoords;
}

//-------------------------------------------------------------------------------------------
} // namespace blackbeard
//-------------------------------------------------------------------------------------------
