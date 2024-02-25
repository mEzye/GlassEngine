#pragma once
#include <Include.h>
namespace gs {
	namespace Grafix {
		struct Vertex
		{
			glm::vec3 position;
			glm::vec3 color;
			glm::vec2 texUV;
		};
		class VBO
		{
		public:
			GLuint ID;
			//VBO(GLfloat* vertices, GLsizeiptr size);
			VBO(std::vector<Vertex>& vertices);

			void Bind();
			void Unbind();
			void Delete();

		};
	}
}


