#include "AtlasManager.h"
namespace gs {
	namespace Grafix {
		namespace Texture {
			bool AtlasAuto::LoadImages(std::list<ImageForLoad>& ImgForLoad)
			{
				//Прапор, який означає чи все добре із завантаженням зображення, він повертається після завершення завантаження всіх зображень
				bool AllOk = true;
				//Перевірка чи список не пустий
				if (ImgForLoad.size() <= 0) {
					std::cout << "Image list is empty!\n";
					return AllOk = false;
				}
				//Проходження по списку зображень для завантаження
				for (auto Image : ImgForLoad) {
					//Прапор, для перевірки пропуску зображення
					bool skip = false;
					//Цикл який проходиться по списку вже завантажжених зображень чи не існує в ньому таке ж зображення, яке буде завантажено
					for (auto СopySearch : ImagesBytesAndProp) {
						//Перевірка за ім'ям
						if (СopySearch.ImageName == Image.ImageName) {
							std::cout << "Image with same [" << Image.ImageName <<"] name already exists, be skipped!";
							skip = true;
							break;
						}
						//Перевірка за шляхом
						if (СopySearch.ImagePath == Image.ImagePath) {
							std::cout << "Image with same [" << Image.ImagePath << "] path already exists, be skipped!";
							skip = true;
							break;
						}
					}
					//Якщо skip == false, то завантажуємо зображення..
					if (!skip) {
						auto LoadetImage = ImageLoader::GetLoadImageBytes(Image.ImagePath.c_str());
						if (LoadetImage.first != nullptr) {
							//..зберігання всіх його властивостей
							ImageBytesAndProp PushImage(LoadetImage.first, LoadetImage.second,Image.ImageName, Image.ImagePath);
							//..і добавлення його в кінець списку
							ImagesBytesAndProp.push_back(PushImage);
						}
					}
				}
				return AllOk;
			}
		}
	}
}