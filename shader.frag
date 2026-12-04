
#version 330

in vec2 fragTexCoord;
in float height;

uniform sampler2D heightmap;

out vec4 finalColor;

void main() {
    vec4 darkblue = vec4(0.0, 0.13, 0.18, 1.0);
    vec4 lightblue = vec4(1.0, 1.0, 1.0, 1.0);

    // finalColor = mix(darkblue, lightblue, height);
    finalColor = vec4(texture(heightmap, fragTexCoord).rgb, 1.0);
}
