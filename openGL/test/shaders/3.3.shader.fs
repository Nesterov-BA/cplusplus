#version 330 core
out vec4 FragColor;

in vec3 ourColor;
in vec2 texCoord;

uniform float brightness;
uniform vec3 lightSource;

uniform sampler2D ourTexture;

void main()
{
    float diffuse = max(0, dot(normalize(lightSource), normalize(ourColor)));
    // FragColor = (diffuse + brightness) / (1 + brightness) * texture(ourTexture, texCoord);
    FragColor = (diffuse + brightness) / (1 + brightness) * vec4(1, 1, 1, 1);
    //    FragColor = vec4(ourColor, 1.0);
}
