#pragma once
#include <Include.h>
namespace gs {
	namespace Grafix {
		class EBO
		{
		public:
			GLuint ID;
			//EBO(GLuint* indices, GLsizeiptr size);
			EBO(std::vector<GLuint>& indices);

			void Bind();
			void Unbind();
			void Delete();
		};
	}
}


