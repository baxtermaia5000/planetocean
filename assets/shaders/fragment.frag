#version 460 core

out vec4 fragColor;

in vec2 TexCoord;

uniform sampler2D boxTexture;

void main(){
//fragColor = vec4(TexCoord, 0.0, 1.0);
fragColor = texture(boxTexture, TexCoord);
};
 
