#version 330 core
layout(location = 0) in vec3 Position;
uniform mat4 modelMatrix;
uniform mat4 MVP;
out vec3 worldPos;

void main() {
    vec4 wp = modelMatrix * vec4(Position, 1.0f);
    worldPos = wp.xyz;
    gl_Position = MVP * vec4(Position, 1.0f);
}
