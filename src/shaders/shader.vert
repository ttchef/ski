
#version 330

in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec3 vertexNormal;
in vec4 vertexColor;

uniform mat4 mvp;
uniform mat4 matModel;
uniform mat4 matNormal;

uniform sampler2D heightmap;

out vec3 fragPosition;
out vec2 fragTexCoord;
out vec3 fragNormal;
out float height;

void main() {
    vec2 uv = vertexTexCoord;
    float displacement = texture(heightmap, uv).r * 3200.0;
    vec3 displaced_position = vertexPosition + vec3(0.0, displacement, 0.0);

    fragPosition = vec3(matModel * vec4(displaced_position, 1.0));
    fragTexCoord = vertexTexCoord;
    fragNormal = normalize(vec3(matNormal * vec4(vertexNormal, 1.0)));
    height = displacement / 3200.0;

    gl_Position = mvp * vec4(displaced_position, 1.0);
}
