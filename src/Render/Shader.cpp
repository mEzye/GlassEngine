#include "Shader.h"
namespace gs {
    namespace Grafix {
        Shader::Shader(const char* vertexFile, const char* fragmentFile)
        {
            std::string vertexCode = gs::get_file_contents(vertexFile);
            std::string fragmentCode = gs::get_file_contents(fragmentFile);

            const char* vertexSource = vertexCode.c_str();
            const char* fragmentSource = fragmentCode.c_str();

            //Створення посилання на шейдер
            GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
            //Встановлення вихідного коду для шейдера(
            //Посилання на шейдер кількість рядків шейдера і посилання на нього
            glShaderSource(vertexShader, 1, &vertexSource, NULL);
            //Компіляція
            glCompileShader(vertexShader);
            compileErrors(vertexShader, "VERTEX");

            //Теж саме для фрагментного шейдера
            GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
            glCompileShader(fragmentShader);
            compileErrors(fragmentShader, "FRAGMENT");

            //Створення посилання для програми
            ID = glCreateProgram();

            //Добавлення шейдера в шейдерну програму
            glAttachShader(ID, vertexShader);
            glAttachShader(ID, fragmentShader);
            //Лінкування і збірка шейдерної програми
            glLinkProgram(ID);
            compileErrors(ID, "PROGRAM");

            //Видалення шейдерів, тому що вони вже находяться в програмі
            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);
        }

        void Shader::Activate()
        {
            glUseProgram(ID);
        }

        void Shader::Delete()
        {
            glDeleteProgram(this->ID);
        }

        void Shader::compileErrors(unsigned int shader, const char* type)
        {
            // Stores status of compilation
            GLint hasCompiled;
            // Character array to store error message in
            char infoLog[1024];
            if (type != "PROGRAM")
            {
                glGetShaderiv(shader, GL_COMPILE_STATUS, &hasCompiled);
                if (hasCompiled == GL_FALSE)
                {
                    glGetShaderInfoLog(shader, 1024, NULL, infoLog);
                    std::cout << "SHADER_COMPILATION_ERROR for:" << type << "\n" << infoLog << std::endl;
                }
            }
            else
            {
                glGetProgramiv(shader, GL_LINK_STATUS, &hasCompiled);
                if (hasCompiled == GL_FALSE)
                {
                    glGetProgramInfoLog(shader, 1024, NULL, infoLog);
                    std::cout << "SHADER_LINKING_ERROR for:" << type << "\n" << infoLog << std::endl;
                }
            }
        }
    }

}