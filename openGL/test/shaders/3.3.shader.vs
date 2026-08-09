#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 normals;
layout(location = 2) in vec2 texCoords;

out vec3 ourColor;
out vec2 texCoord;

uniform mat4 transform;

void main()
{
    gl_Position = transform * vec4(aPos, 1);
    ourColor = mat3(transform) * normals;
    // ourColor = vec3(transform * vec4(aPos, 1));
    texCoord = texCoords;
}
