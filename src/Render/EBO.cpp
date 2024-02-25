#include "EBO.h"
namespace gs {
	namespace Grafix {
		EBO::EBO(std::vector<GLuint>& indices)
		{
			//Створення Буфера вершин
			glGenBuffers(1, &ID);
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);

			//Завантаження вертексів(вершин) в цей буфер              встановлення параметру для буфера
			glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);
		}

		void EBO::Bind()
		{
			//Встановлення поточного буфера вершин для зміни
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
		}

		void EBO::Unbind()
		{
			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
		}

		void EBO::Delete()
		{
			glDeleteBuffers(1, &ID);
		}
	}
}