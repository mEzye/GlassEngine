#pragma once
#include <Include.h>
#include "TextureManager.h"
namespace gs {
	namespace Grafix {
		namespace Texture {
			struct ImageForLoad
			{
				std::string ImagePath;
				std::string ImageName;

				ImageForLoad(const std::string& ImagePath, const std::string& ImageName)
					: ImagePath(ImagePath), ImageName(ImageName)
				{}
				ImageForLoad(const ImageForLoad& other)
					: ImagePath(other.ImagePath), ImageName(other.ImageName)
				{}
			};

			struct ImageBytesAndProp
			{
				unsigned char* ImageBytes;
				ImageLoader::ImageProperties ImageProp;
				std::string ImageName;
				std::string ImagePath;
				

				ImageBytesAndProp(unsigned char* ImageBytes, const ImageLoader::ImageProperties& ImageProp, const std::string& ImageName, const std::string& ImagePath)
					: ImageBytes(ImageBytes), ImageProp(ImageProp), ImageName(ImageName), ImagePath(ImagePath)
				{
				}
			};

			class AtlasAuto {
				bool LoadImages(std::list<ImageForLoad>& ImgForLoad);
			protected:
				std::list<ImageBytesAndProp> ImagesBytesAndProp;

				Texture::TextureProperties AtlasTextureProperties;
			};
			class AtlasManager {

			};
		}
	}
}

