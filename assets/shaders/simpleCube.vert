
layout(location = 0) in vec3 position;
layout(location = 1) in vec2 texcoords;

uniform mat4 viewProjMatrix;

out vec3 worldPosition;
out vec2 passTexcoords;

vec4 getPosition() {
    vec4 pos = vec4(position, 1.0);

    return pos;
}

void main()
{
    vec4 worldPos = getPosition();

    gl_Position = viewProjMatrix * worldPos;

    passTexcoords = texcoords;
}
