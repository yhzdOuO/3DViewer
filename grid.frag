#version 330 core
in vec3 worldPos;
uniform float lineWidth = 0.01;
uniform float lineWidth2 = 0.01;
uniform vec3 lineColor = vec3(0.5f, 0.5f, 0.5f);
uniform vec3 lineColor2 = vec3(0.8f, 0.8f, 0.8f);
out vec4 FragColor;

void main() {
    float w = fwidth(worldPos.x);

    float fx = mod(worldPos.x - 0.5, 1.0f);
    float fy = mod(worldPos.y - 0.5, 1.0f);
    float line = min(fx, fy);
    float grid = 1.0 - smoothstep(lineWidth, lineWidth + w, line);
    if (grid > 0) {
        FragColor = vec4(lineColor, grid);
        return;
    }

    fx = mod(fx, 0.1f);
    fy = mod(fy, 0.1f);
    line = min(fx, fy);
    float grid2 = 1.0 - smoothstep(lineWidth2, lineWidth2 + w, line);
    if (grid2 > 0) {
        FragColor = vec4(lineColor2, grid2);
        return;
    }

    discard;
}
