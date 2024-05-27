#include "Texture.h"

namespace gs {
	namespace Grafix {
        TextureOldLoader::TextureOldLoader(const char* image, GLenum texType, GLuint slot, GLenum format, GLenum pixelType)
        {
            this->type = texType;
            // Висота, ширина та кількість кольорових каналів(RGB || RGBA)
            int widthImg, heightImg, numColch;
            stbi_set_flip_vertically_on_load(true);
            unsigned char* bytes = stbi_load(image, &widthImg, &heightImg, &numColch, 0);

            //Генерація одної текстури
            glGenTextures(1, &ID);
            //Активація слота текстури
            glActiveTexture(GL_TEXTURE0 + slot);
            unit = slot;
            //Встановлення текстури для роботи
            glBindTexture(texType, ID);

            //втсановлення параметрів для текстури
            //Параметри поведінки текстури при масштабуванні (Інтерполяція)
            glTexParameteri(texType, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(texType, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

            //Параметри поведінки текстури, при зміні текстурних координат (-і означає інтеджер)(Повторення)
            glTexParameteri(texType, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(texType, GL_TEXTURE_WRAP_T, GL_REPEAT);

            // float flatColor[] = {1.0, 1.0, 1.0, 1.0};
            //glTexParameterfv(texType, GL_TEXTURE_BORDER_COLOR, flatColor);
            //Генерація текстури
            glTexImage2D(texType, 0, GL_RGBA, widthImg, heightImg, 0, format, pixelType, bytes);
            //Створення різних масштабів текстури
            glGenerateMipmap(texType);
            //Звільнення мвсиву з загруженою картинкою
            stbi_image_free(bytes);
            //Дебінд текстури
            glBindTexture(texType, 0);
        }

        void TextureOldLoader::texUnit(Shader& shader, const char* uniform, GLuint unit)
        {
            //Створення змінної вказівника на юніт-змінну в шейдері
            GLuint texUni = glGetUniformLocation(shader.ID, uniform);
            //Активація шейдера
            shader.Activate();
            //Передавання текстури в шейдер
            glUniform1i(texUni, unit);
        }
        void TextureOldLoader::Bind()
        {
            glActiveTexture(GL_TEXTURE0 + unit);
            glBindTexture(type, ID);
        }

        void TextureOldLoader::Unbind()
        {
            glBindTexture(type, 0);
        }

        void TextureOldLoader::Delete()
        {
            glDeleteTextures(1, &ID);
        }
	}
}