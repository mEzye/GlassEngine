#include "AtlasManager.h"
namespace gs {
	namespace Grafix {
		namespace Texture {
			bool AtlasAuto::LoadImages(std::list<ImageForLoad>& ImgForLoad)
			{
				bool AllOk = true;
				if (ImgForLoad.size() <= 0) {
					std::cout << "Image list is empty!\n";
					return AllOk = false;
				}
				for (auto Image : ImgForLoad) {
					bool skip = false;
					for (auto ÑopySearch : ImagesBytesAndProp) {
						if (ÑopySearch.ImageName == Image.ImageName) {
							std::cout << "Image with same [" << Image.ImageName <<"] name already exists, be skipped!";
							skip = true;
							break;
						}
						if (ÑopySearch.ImagePath == Image.ImagePath) {
							std::cout << "Image with same [" << Image.ImagePath << "] path already exists, be skipped!";
							skip = true;
							break;
						}
					}
					if (!skip) {
						auto LoadetImage = ImageLoader::GetLoadImageBytes(Image.ImagePath.c_str());
						if (LoadetImage.first != nullptr) {
							ImageBytesAndProp PushImage(LoadetImage.first, LoadetImage.second,Image.ImageName, Image.ImagePath);
							ImagesBytesAndProp.push_back(PushImage);
						}
					}
				}
				return AllOk;
			}
		}
	}
}