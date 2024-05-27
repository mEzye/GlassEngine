#pragma once
#include <Include.h>
namespace gs{
	namespace Grafix {
		namespace ImageLoader
		{
			//Структура властивостей зображення
			struct ImageProperties
			{
				int widthImg, heightImg, numColch;

				ImageProperties(int widthImg, int heightImg, int numColch)
					: widthImg(widthImg), heightImg(heightImg), numColch(numColch)
				{
				}

				// Копіювальний конструктор
				ImageProperties(const ImageProperties& other)
					: widthImg(other.widthImg), heightImg(other.heightImg), numColch(other.numColch)
				{
				}
			};
			
			//Вертає пару за значенням (ОБОВ'ЯЗКОВО очищувати масив байтів за допомгою stbi_image_free() ПІСЛЯ ВИКОРИСТАННЯ), вертає nullptr елементи пари, якщо зображення не вдалось завантажити
			std::pair<unsigned char*, ImageProperties> GetLoadImageBytes(const char* ImagePath);
		}

		namespace Texture {
			//Структура параметрів поведінки текстури при масштабуванні і виходу текстурних координат за її межі
			struct TextureParametrs
			{
				const GLenum texType;
				const GLenum format;
				const GLenum pixelType;
				const GLenum MinFilter;
				const GLenum MagFilter;
				const GLenum Wrap_S;
				const GLenum Wrap_T;

				TextureParametrs(const GLenum& texType, const GLenum& format, const GLenum& pixelType,
					const GLenum& MinFilter, const GLenum& MagFilter,
					const GLenum& Wrap_S, const GLenum& Wrap_T)
					: texType(texType), format(format), pixelType(pixelType),
					MinFilter(MinFilter), MagFilter(MagFilter),
					Wrap_S(Wrap_S), Wrap_T(Wrap_T)
				{}
			};

			//Структура властивостей самої текстури, яка встановлюється пілся генерації(ID, ширина, висота, кількість кольорових каналів(RGB || RGBA), назва)
			struct TextureProperties
			{
				GLuint ID;
				int widthImg, heightImg, numColch;
				GLuint texType;
				std::string imagePath;

				TextureProperties(const GLuint& ID, int widthImg, int heightImg, int numColch, const GLuint& texType, const std::string& imagePath)
					: ID(ID), widthImg(widthImg), heightImg(heightImg), numColch(numColch), texType(texType), imagePath(imagePath)
				{
				}

				TextureProperties() = default;

				// Копіювальний конструктор
				TextureProperties(const TextureProperties& other)
					: ID(other.ID), widthImg(other.widthImg), heightImg(other.heightImg), numColch(other.numColch), texType(other.texType), imagePath(other.imagePath)
				{
				}

				// Оператор копіювального присвоєння
				TextureProperties& operator=(const TextureProperties& other) {
					if (this != &other) {
						ID = other.ID;
						widthImg = other.widthImg;
						heightImg = other.heightImg;
						numColch = other.numColch;
						texType = other.texType;
						imagePath = other.imagePath;
					}
					return *this;
				}
			};

			struct TextureForLoad
			{
				std::string TexturePath;
				TextureParametrs TexFilterParam;

				TextureForLoad(const std::string& TexturePath, const TextureParametrs& TexFilterParam)
					: TexturePath(TexturePath), TexFilterParam(TexFilterParam)
				{
				}
			};
			//Список текстур для завантаження (Назва ключа для пошуку текстури, Параметри текстури для завантаження)
			struct TexturesMapForLoad
			{
				std::map<std::string, TextureForLoad> MapForLoad;
			};


			class TextureManager
			{
			public:

				TextureManager();
				~TextureManager();
				//Завантаження текстури за шляхом файлу
				bool LoadTexture(const char* TexturePath, const char* TextureNameKey, const TextureParametrs& TextureParametrs);
				//Завантаження текстури із масиву байтів
				bool LoadTexture(std::pair<unsigned char*, ImageLoader::ImageProperties> ImagePair, const char* TextureNameKey, const TextureParametrs& TextureParametrs);

				//Зв'язати текстуру з юніт-змінною у конкретному слоті у шейдері
				void LinkTextureUnit(Shader& shader, const char* uniform, GLuint slotForTexture);
				//Бінд текстури, Слот для текстури та її Ключ ім'я
				bool Bind(GLuint slotOfTexture, const char* TextureNameKey);
				//Дебынг текстури
				void Unbind(GLenum TexturesType);
				bool Delete(const char* TextureNameKey);
			protected:
				//Список усіх текстур
				std::map<std::string, TextureProperties> AllTexturesMap;



				//Отримати кількість текстур
				int getTexturesCount();
				//Встановити кількість текстур
				void setTexturesCount(const int textureCount);
				//Збільшити кількість текстур на 1
				void incrementTextureCount();
				//Зменшити кількість текстур на 1
				void decrementTextureCount();

				//Кількість текстур
				static int TexturesCount;
			};
		}
	}
}
