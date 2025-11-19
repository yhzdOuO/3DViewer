#version 330 core
layout(location = 0) in vec3 vectorPosition;
layout(location = 2) in vec3 vectorNormal;
uniform mat4 modelViewMatrix;
//uniform mat4 projectionMatrix;
uniform mat3 normalMatrix;
uniform mat4 MVP;

uniform vec3 lightIdensity;
uniform vec3 eyeLightPosition; //processed by modelViewMatrix
uniform vec3 ka;
uniform vec3 kd;
uniform vec3 ks;
uniform float shininess;

flat out vec3 color;

vec3 phong(vec3 eyeNormal, vec3 eyePosition) {
    vec3 l = normalize( eyeLightPosition - eyePosition );
    vec3 v = normalize( -eyePosition );
    vec3 n = normalize( eyeNormal );
    vec3 h = normalize( l + v );
    return lightIdensity * (
                ka
            + kd * max( dot( l, n ), 0.0f )
            + ks * pow( max( dot( h, n ), 0.0f ), shininess )
                );
}

void main() {
    vec3 eyePosition = vec3( modelViewMatrix * vec4( vectorPosition, 1.0f ) );
    vec3 eyeNormal = normalize( normalMatrix * vectorNormal );
    color = phong(eyeNormal, eyePosition);

    gl_Position = MVP * vec4( vectorPosition, 1.0f );
}
