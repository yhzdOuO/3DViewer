#version 330 core
in vec3 eyePosition;
in vec3 eyeNormal;
uniform vec3 lightIdensity;
uniform vec3 eyeLightPosition; //processed by modelViewMatrix
uniform vec3 ka;
uniform vec3 kd;
uniform vec3 ks;
uniform float shininess;
out vec4 FragColor;
vec3 phong() {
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
    FragColor = vec4(phong(), 1.0);
}
