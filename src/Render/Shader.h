#pragma once
#include <Include.h>

namespace gs {
	namespace Grafix {
		//Клас Шейдера
		class Shader
		{
		public:
			GLuint ID;
			Shader(const char* vertexFile, const char* fragmentFile);

			void Activate();
			void Delete();
		private:
			void compileErrors(unsigned int shader, const char* type);
		};
	}
}