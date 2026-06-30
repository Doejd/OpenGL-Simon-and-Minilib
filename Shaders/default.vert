#version 460 core
layout (location = 0) in vec3 aPos;

uniform vec2 offset;
uniform vec2 size;
uniform mat4 projection;

void main() {
    vec2 pos = (aPos.xy * size) + offset;
    gl_Position = projection * vec4(pos, aPos.z, 1.0);
}