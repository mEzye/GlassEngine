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
			//
			//		**Для виконання для класу AtlasAuto**
			//
			//	Потрібно добавити систему створення атласу та збереження інформації про кожне зображення на атласі
			//	---Перший метод автоматитчного сортування елементів: Система завантаження зображення у вигляді 
			//	відсортованих по розміру зображень і компактного їх розміщення їх на текстурі зі збереженням усієї потрібної інформації
			//	про кожне зображення( бажано щоб атлас був парного розміру по висоті/ширині)
			//	---Другий метод автоатласу: атлам у вигляді одинакової квадратоної сітки, де розмір елемента може бути заданий в ручну 
			//	або вибраний із найбільшої висоти та найбільшої ширини текстури, або найбільшої висоти/ширини(залежно що більше) текстури в списку текстур
			//
			//	*************
			//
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

