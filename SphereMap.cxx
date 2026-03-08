#include <stdio.h>
#include <stdlib.h>

#include <QImage>
#include <QColor>
#include <QCoreApplication>
#include <QFileInfo>
#include <QDir>
#include <QVector>

#include "BIOStream.h"
#include "MapProjection.h"

using namespace blackbeard;

int main(int argc, char **argv)
{
	int res = -1;

	if(argc < 3)
	{
		fprintf(stdout, "spheremap <molliweide image> <output.png>\n");
		return res;
	}


	QString pluginDir;
	QFileInfo appFile(argv[0]);
	QDir d = appFile.absolutePath();
	d.cd("plugins");
	pluginDir = d.absolutePath();
	pluginDir = QDir::toNativeSeparators(pluginDir);
	QCoreApplication::setLibraryPaths(QStringList(pluginDir));

	QImage inImage;
	
	if(inImage.load(QString::fromUtf8(argv[1])))
	{
		int ix, iy;
		QImage outImage(inImage.width(), inImage.height(), QImage::Format_ARGB32);
		MapProjection projMec(MapProjection::e_projectMercator);
		MapProjection projMol(MapProjection::e_projectMollweide);
		
		QVector<tfloat32> yList, poList;

		for(iy = 0; iy < outImage.height(); iy++)
		{
			for(ix = 0; ix < outImage.width(); ix++)
			//ix = 0;
			{
				tfloat32 xPos = (static_cast<tfloat32>(ix) + 0.5f) / static_cast<tfloat32>(outImage.width());
				tfloat32 yPos = (static_cast<tfloat32>(iy) + 0.5f) / static_cast<tfloat32>(outImage.height());
				yList.append(yPos);

				PolarCoordinates p = projMec.toSpherical(QVector2D(xPos, yPos));
				poList.append(p.latitude());

				QVector2D mCoord = projMol.toMap(p);
				int jx = static_cast<int>(mCoord.x() * static_cast<tfloat32>(outImage.width()));
				int jy = static_cast<int>(mCoord.y() * static_cast<tfloat32>(outImage.height()));
				outImage.setPixelColor(ix, iy, inImage.pixelColor(jx, jy));
			}
		}
		
		if(outImage.save(argv[2]))
		{
			res = 0;
		}
		else
		{
			fprintf(stdout, "Failed to write image file '%s'\n", argv[2]);
		}
	}
	else
	{
		fprintf(stdout, "Failed to open image file '%s'\n", argv[1]);
	}
	return res;
}

