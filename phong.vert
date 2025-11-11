#version 330 core
layout(location = 0) in vec3 vectorPosition;
layout(location = 1) in vec3 vectorNormal;
uniform mat4 modelViewMatrix;
//uniform mat4 projectionMatrix;
uniform mat3 normalMatrix;
uniform mat4 MVP;
out vec3 eyePosition;
out vec3 eyeNormal;

void main() {
    eyePosition = vec3( modelViewMatrix * vec4( vectorPosition, 1.0f ) );
    eyeNormal = normalize( normalMatrix * vectorNormal );
    gl_Position = MVP * vec4( vectorPosition, 1.0f );
}
