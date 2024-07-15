#pragma once
#include <Include.h>
#include "TextureManager.h"
namespace gs {
	namespace Grafix {
		namespace Texture {
			//Структура підготовленого зображення для завантаження
			struct ImageForLoad
			{
				//Шлях до зображення
				std::string ImagePath;
				//Ім'я зображення
				std::string ImageName;
				//Конструктор який приймає кожен параметр по окремо
				ImageForLoad(const std::string& ImagePath, const std::string& ImageName)
					: ImagePath(ImagePath), ImageName(ImageName)
				{}
				//Приймає елемент структури цього типу (конструктор копіювання)
				ImageForLoad(const ImageForLoad& other)
					: ImagePath(other.ImagePath), ImageName(other.ImageName)
				{}
			};

			//Структура байтів і властивостей зображення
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

			//Класс автоматичного атласу
			class AtlasAuto {
				/// <summary>
				/// Метод для завантаження зображень в список сирих зображень
				/// </summary>
				/// <param name="ImgForLoad">список для завантаження зображень в атлас</param>
				/// <returns></returns>
				bool LoadImages(std::list<ImageForLoad>& ImgForLoad);
			protected:
				//Список властивостей кожного зображення
				std::list<ImageBytesAndProp> ImagesBytesAndProp;

				//Список властивостей текстури атласу
				Texture::TextureProperties AtlasTextureProperties;
			};
			class AtlasManager {

			};
		}
	}
}

