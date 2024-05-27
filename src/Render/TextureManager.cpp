#include "TextureManager.h"
#include <memory>

namespace gs {
    namespace Grafix {
        namespace ImageLoader{
            std::pair<unsigned char*, ImageProperties> GetLoadImageBytes(const char* ImagePath) {
                stbi_set_flip_vertically_on_load(true);
                ImageProperties ImgProp(0,0,0);
                unsigned char* bytes = stbi_load(ImagePath, &ImgProp.widthImg, &ImgProp.heightImg, &ImgProp.numColch, 0);
                if (bytes == nullptr) {
                    std::cout << "Image [" << ImagePath << "] loading error or file not found!\n";
                }
                return std::make_pair(bytes,ImgProp);
            }

        }

        namespace Texture {
            int TextureManager::TexturesCount = 0;
            TextureManager::TextureManager()
            {
            }

            TextureManager::~TextureManager()
            {
            }

            bool TextureManager::LoadTexture(const char* TexturePath, const char* TextureNameKey, const TextureParametrs& TextureParametrs)
            {
                bool AllOk = true;
                //Змінна параметрів текстури
                std::unique_ptr<TextureProperties> TexProp = std::make_unique<TextureProperties>();
                TexProp->texType = TextureParametrs.texType;
                //Ширина, висота та кількість кольорових каналів(RGB || RGBA)
                int widthImg, heightImg, numColch;
                stbi_set_flip_vertically_on_load(true);
                unsigned char* bytes = nullptr;

                auto ImagePair = ImageLoader::GetLoadImageBytes(TexturePath);
                if (ImagePair.first == nullptr) {
                    AllOk = false;
                }

                bytes = ImagePair.first;
                TexProp->widthImg = ImagePair.second.widthImg;
                TexProp->heightImg = ImagePair.second.heightImg;
                TexProp->numColch = ImagePair.second.numColch;

                //Генерація одної текстури
                glGenTextures(1, &TexProp->ID);

                //Активація слота текстури
                glActiveTexture(GL_TEXTURE0);
                //Встановлення текстури для роботи
                glBindTexture(TextureParametrs.texType, TexProp->ID);

                //втсановлення параметрів для текстури
                //Параметри поведінки текстури при масштабуванні (Інтерполяція)
                glTexParameteri(TextureParametrs.texType, GL_TEXTURE_MIN_FILTER, TextureParametrs.MinFilter);
                glTexParameteri(TextureParametrs.texType, GL_TEXTURE_MAG_FILTER, TextureParametrs.MagFilter);

                //Параметри поведінки текстури, при зміні текстурних координат (-і означає інтеджер)(Повторення)
                glTexParameteri(TextureParametrs.texType, GL_TEXTURE_WRAP_S, TextureParametrs.Wrap_S);
                glTexParameteri(TextureParametrs.texType, GL_TEXTURE_WRAP_T, TextureParametrs.Wrap_T);

                //Генерація текстури
                glTexImage2D(TextureParametrs.texType, 0, GL_RGBA, TexProp->widthImg, TexProp->heightImg, 0, TextureParametrs.format, TextureParametrs.pixelType, bytes);
                //Створення різних масштабів текстури
                glGenerateMipmap(TextureParametrs.texType);
                //Звільнення мвсиву з загруженою картинкою
                stbi_image_free(bytes);
                //Дебінд текстури
                glBindTexture(TextureParametrs.texType, 0);

                auto result = this->AllTexturesMap.emplace(TextureNameKey, *TexProp);
                if (!result.second) {
                    std::cout << "Texture with the same NameKey already exists!\n";
                    AllOk = false;
                    glDeleteTextures(1, &TexProp->ID);
                    return AllOk;
                }
                return AllOk;
            }
            bool TextureManager::LoadTexture(std::pair<unsigned char*, ImageLoader::ImageProperties> ImagePair, const char* TextureNameKey, const TextureParametrs& TextureParametrs)
            {
                bool AllOk = true;
                //Змінна параметрів текстури
                std::unique_ptr<TextureProperties> TexProp = std::make_unique<TextureProperties>();
                TexProp->texType = TextureParametrs.texType;

                if (ImagePair.first == nullptr) {
                    std::cout << "Image bytes is empty!\n";
                    AllOk = false;
                }

                unsigned char* bytes = ImagePair.first;
                TexProp->widthImg = ImagePair.second.widthImg;
                TexProp->heightImg = ImagePair.second.heightImg;
                TexProp->numColch = ImagePair.second.numColch;

                ImagePair.first = nullptr;
                //Генерація одної текстури
                glGenTextures(1, &TexProp->ID);



                //Активація слота текстури
                glActiveTexture(GL_TEXTURE0);
                //Встановлення текстури для роботи
                glBindTexture(TextureParametrs.texType, TexProp->ID);

                //втсановлення параметрів для текстури
                //Параметри поведінки текстури при масштабуванні (Інтерполяція)
                glTexParameteri(TextureParametrs.texType, GL_TEXTURE_MIN_FILTER, TextureParametrs.MinFilter);
                glTexParameteri(TextureParametrs.texType, GL_TEXTURE_MAG_FILTER, TextureParametrs.MagFilter);

                //Параметри поведінки текстури, при зміні текстурних координат (-і означає інтеджер)(Повторення)
                glTexParameteri(TextureParametrs.texType, GL_TEXTURE_WRAP_S, TextureParametrs.Wrap_S);
                glTexParameteri(TextureParametrs.texType, GL_TEXTURE_WRAP_T, TextureParametrs.Wrap_T);

                //Генерація текстури
                glTexImage2D(TextureParametrs.texType, 0, GL_RGBA, TexProp->widthImg, TexProp->heightImg, 0, TextureParametrs.format, TextureParametrs.pixelType, bytes);
                //Створення різних масштабів текстури
                glGenerateMipmap(TextureParametrs.texType);
                //Звільнення мвсиву з загруженою картинкою
                stbi_image_free(bytes);
                //Дебінд текстури
                glBindTexture(TextureParametrs.texType, 0);

                auto result = this->AllTexturesMap.emplace(TextureNameKey, *TexProp);
                if (!result.second) {
                    std::cout << "Texture with the same NameKey already exists!\n";
                    AllOk = false;
                    glDeleteTextures(1, &TexProp->ID);
                    return AllOk;
                }
                return AllOk;
            }

            int TextureManager::getTexturesCount()
            {
                return TextureManager::TexturesCount;
            }

            void TextureManager::setTexturesCount(const int textureCount)
            {
                TextureManager::TexturesCount = textureCount;
            }
            void TextureManager::incrementTextureCount()
            {
                TextureManager::TexturesCount++;
            }
            void TextureManager::decrementTextureCount()
            {
                TextureManager::TexturesCount--;
            }
            void TextureManager::LinkTextureUnit(Shader& shader, const char* uniform, GLuint slotForTexture)
            {
                //Створення змінної вказівника на юніт-змінну в шейдері
                GLuint texUni = glGetUniformLocation(shader.ID, uniform);
                //Активація шейдера
                shader.Activate();
                //Передавання текстури в шейдер
                glUniform1i(texUni, slotForTexture);
            }
            bool TextureManager::Bind(GLuint slotOfTexture, const char* TextureNameKey)
            {
                if (AllTexturesMap.count(TextureNameKey) > 0) {
                    auto texture = AllTexturesMap.find(TextureNameKey);
                    glActiveTexture(GL_TEXTURE0 + slotOfTexture);
                    glBindTexture(texture->second.texType, texture->second.ID);
                    return true;
                }
                else
                {
                    std::cout << "Texture name [" << TextureNameKey << "] not found!";
                    return false;
                }
            }
            void TextureManager::Unbind(GLenum TexturesType)
            {
                glBindTexture(TexturesType, 0);
            }
            bool TextureManager::Delete(const char* TextureNameKey)
            {
                if (AllTexturesMap.count(TextureNameKey) > 0) {
                    auto texture = AllTexturesMap.find(TextureNameKey);
                    glDeleteTextures(1, &texture->second.ID);
                    AllTexturesMap.erase(texture);
                    return true;
                }
                else
                {
                    std::cout << "Texture for delete named [" << TextureNameKey << "] not found!";
                    return false;
                }
            }
        }
    }
}