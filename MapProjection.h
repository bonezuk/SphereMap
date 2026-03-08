//-------------------------------------------------------------------------------------------
#ifndef __ALPHAWHITE_BLACKBEARD_MAPPROJECTION_H
#define __ALPHAWHITE_BLACKBEARD_MAPPROJECTION_H
//-------------------------------------------------------------------------------------------

#include "PolarCoordinates.h"

//-------------------------------------------------------------------------------------------
namespace blackbeard
{
//-------------------------------------------------------------------------------------------

class MapProjection
{
	public:
	
		typedef enum
		{
			e_projectMollweide = 0,
			e_projectMercator
		} Type;
		
	public:
		MapProjection();
		MapProjection(Type t);
		virtual ~MapProjection();
		
		virtual Type type() const;
		
		virtual QVector2D toMap(const PolarCoordinates& polarCoordinates) const;
		virtual PolarCoordinates toSpherical(const QVector2D& mapCoordinates) const;
		
	private:
	
		Type m_type;
		
		virtual tfloat32 molProjFunction(tfloat32 x,tfloat32 y) const;
		virtual tfloat32 molProFDerivative(tfloat32 x) const;
		virtual tfloat32 iterateMolProj(tfloat32 x0,tfloat32 y) const;
		virtual QVector2D toMapMollweide(const PolarCoordinates& polarCoordinates) const;
		virtual PolarCoordinates toSphericalMollweide(const QVector2D& mapCoordinates) const;

		virtual tfloat32 mercatorLatToMap(const tfloat32& theta) const;

		virtual QVector2D toMapMercator(const PolarCoordinates& polarCoordinates) const;
		virtual PolarCoordinates toSphericalMercator(const QVector2D& mapCoordinates) const;
};

//-------------------------------------------------------------------------------------------
} // namespace blackbeard
//-------------------------------------------------------------------------------------------
#endif
//-------------------------------------------------------------------------------------------

