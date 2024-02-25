#include "VAO.h"
namespace gs {
	namespace Grafix {
		VAO::VAO()
		{
			//Створення масиву VAO(ПОРЯДОК ВАЖЛИВИЙ) тобто масиву вказівників на масиви вершин
			glGenVertexArrays(1, &ID);
		}

		void VAO::LinkAttrib(VBO& VBO, GLuint layout, GLuint numComponents, GLenum type, GLsizeiptr stride, void* offset)
		{
			VBO.Bind();
			//Встановлення вертекс атрибуту
			glVertexAttribPointer(layout, numComponents, type, GL_FALSE, stride, offset);
			//Ввімкнення масиву атрибутів (і його початок)
			glEnableVertexAttribArray(layout);
			VBO.Unbind();
		}

		void VAO::Bind()
		{
			//Встановлення поточного(порядок важливий(спочатку vao далі vbo)) масиву VAO, 
			//який являє собою масив вказівників на масиви VBO
			glBindVertexArray(ID);
		}

		void VAO::Unbind()
		{
			glBindVertexArray(0);
		}

		void VAO::Delete()
		{
			glDeleteVertexArrays(1, &ID);
		}

	}
}