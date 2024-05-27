#pragma once
#include <Include.h>

namespace gs {
	namespace Grafix {
		class TextureOldLoader
		{
		public:
			GLuint ID;
			GLuint type;
			GLuint unit;
			TextureOldLoader(const char* image, GLenum texType, GLuint slot, GLenum format, GLenum pixelType);

			void texUnit(Shader& shader, const char* uniform, GLuint unit);
			void Bind();
			void Unbind();
			void Delete();
		};
	}
}


