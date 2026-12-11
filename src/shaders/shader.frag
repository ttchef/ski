
#version 330

in vec2 fragTexCoord;
in vec3 fragNormal;
in float height;

out vec4 finalColor;

void main() {
    vec4 darkblue = vec4(0.0, 0.13, 0.18, 1.0);
    vec4 lightblue = vec4(1.0, 1.0, 1.0, 1.0);

    vec3 sun_dir = normalize(vec3(0.2, 0.3, 0.3));
    float brightness = max(dot(fragNormal, sun_dir), 0.1);

    vec4 color = mix(darkblue, lightblue, height);
    finalColor = vec4(color.rgb * brightness, color.a);
}
