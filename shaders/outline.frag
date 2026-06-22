uniform sampler2D texture;
uniform vec2 textureSize;   // tamaño de la textura en píxeles
uniform float thickness;    // grosor del outline
uniform vec4 outlineColor;
uniform bool active;

void main() {
    vec2 uv = gl_TexCoord[0].xy;
    vec4 pixel = texture2D(texture, uv);

    if (!active) {
        gl_FragColor = gl_Color * pixel;
        return;
    }

    // Si el pixel actual es transparente, revisar vecinos
    if (pixel.a < 0.1) {
        vec2 offsets[8];
        vec2 step = thickness / textureSize;

        offsets[0] = vec2(-step.x,  0);
        offsets[1] = vec2( step.x,  0);
        offsets[2] = vec2( 0, -step.y);
        offsets[3] = vec2( 0,  step.y);
        offsets[4] = vec2(-step.x, -step.y);
        offsets[5] = vec2( step.x, -step.y);
        offsets[6] = vec2(-step.x,  step.y);
        offsets[7] = vec2( step.x,  step.y);

        for (int i = 0; i < 8; i++) {
            if (texture2D(texture, uv + offsets[i]).a > 0.1) {
                gl_FragColor = outlineColor;
                return;
            }
        }
    }

    gl_FragColor = gl_Color * pixel;
}