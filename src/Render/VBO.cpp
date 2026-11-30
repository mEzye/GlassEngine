#include "VBO.h"
namespace gs {
	namespace Grafix {
		//VBO::VBO(GLfloat* vertices, GLsizeiptr size)
		VBO::VBO(std::vector<Vertex>& vertices)
		{
			//Створення Буфера вершин
			glGenBuffers(1, &ID);
			glBindBuffer(GL_ARRAY_BUFFER, ID);

			//Завантаження вертексів(вершин) в цей буфер              встановлення параметру для буфера
			glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);
		}

		void VBO::Bind()
		{
			//Встановлення поточного буфера вершин для зміни
			glBindBuffer(GL_ARRAY_BUFFER, ID);
		}

		void VBO::Unbind()
		{
			glBindBuffer(GL_ARRAY_BUFFER, 0);
		}

		void VBO::Delete()
		{
			glDeleteBuffers(1, &ID);
		}

	}
}
