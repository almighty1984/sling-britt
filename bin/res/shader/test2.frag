//#version 440

uniform sampler2D texture;

uniform vec3 color;
uniform vec3 screen_color;

void main() {
    // lookup the pixel in the texture
    vec4 pixel = texture2D(texture, gl_TexCoord[0].xy);

    vec4 sc = vec4(screen_color.r / 255.0, screen_color.g / 255.0, screen_color.b / 255.0, 1.0);
    vec4 c = vec4(color.r / 255.0, color.g / 255.0, color.b / 255.0, 1.0);
    vec4 sum = vec4(((sc.rgb / 2.0) + (c.rgb / 2.0) ), 1.0);

    // multiply it by the color
    gl_FragColor = pixel * sum;
    
}
