#include "Mesh.h"

void Mesh::SetUp()
{
    // Build buffer
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, & VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, _vertices.size() * sizeof(Vertex), _vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, _indices.size() * sizeof(unsigned int),_indices.data(), GL_STATIC_DRAW);
    
    // Position location = 0
    glVertexAttribPointer(0,3,GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)0);
    glEnableVertexAttribArray(0);
    // Normal location = 1
    glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(Vertex), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // Tangent location = 2
    glVertexAttribPointer(2,3,GL_FLOAT,GL_FALSE, sizeof(Vertex),(void * )(6 * sizeof(float)) );
    glEnableVertexAttribArray(2);
    // Bitangent location = 3
    glVertexAttribPointer(3,3,GL_FLOAT,GL_FALSE, sizeof(Vertex),(void * )(9 * sizeof(float)) );
    glEnableVertexAttribArray(3);
    // Color location = 4
    glVertexAttribPointer(4,4,GL_FLOAT,GL_FALSE, sizeof(Vertex),(void * )(12 * sizeof(float)) );
    glEnableVertexAttribArray(4);

    // //Texcoord0 location = 4
    // glVertexAttribPointer(4,2,GL_FLOAT,GL_FALSE, sizeof(Vertex),(void * )(12 * sizeof(float)) );
    // glEnableVertexAttribArray(4);
    // //Texcoord1 location = 5
    // glVertexAttribPointer(5,2,GL_FLOAT,GL_FALSE, sizeof(Vertex),(void * )(14 * sizeof(float)) );
    // glEnableVertexAttribArray(5);
    // //Texcoord3 location = 6
    // glVertexAttribPointer(6,2,GL_FLOAT,GL_FALSE, sizeof(Vertex),(void * )(16 * sizeof(float)) );
    // glEnableVertexAttribArray(6);
    // //Texcoord4 location = 7
    // glVertexAttribPointer(7,2,GL_FLOAT,GL_FALSE, sizeof(Vertex),(void * )(18 * sizeof(float)) );
    // glEnableVertexAttribArray(7);

    for(unsigned char i = 0; i < 9; ++i)
    {
        glVertexAttribPointer(5 + i,2,GL_FLOAT,GL_FALSE, sizeof(Vertex),(void * )((i * 2 + 16) * sizeof(float)) );
        glEnableVertexAttribArray(5 + i);
    }



    // Unbind VAO
    glBindVertexArray(0);
}

// Mesh.cpp
void Mesh::Draw()
{
    glBindVertexArray(this->VAO);
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(_indices.size()), GL_UNSIGNED_INT, (void*)0);
    glBindVertexArray(0);
}