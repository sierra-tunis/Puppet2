#include "text_graphics.hpp"




template<>
const char* Graphics<Textbox, TextGraphicsCache>::vertex_code = "\n"
"#version 330 core\n"
"layout (location = 0) in vec3 pos;\n"
"layout (location = 1) in vec2 vt;\n"
//"layout (location = 2) int vt_offset;\n"

//"uniform float line_height;\n"
//"uniform float numeric_char_width;\n"
"uniform mat4 position_matrix;\n"

"out vec2 texCoord;\n"

"void main()\n"
"{\n"
"   gl_Position = position_matrix * vec4(pos.x, pos.y, 0, 1.0);\n"
//"	if(vt_offset > 1) {vt.y += line_height;vt.x = numeric_char_width*(vt_offset-2);}\n"
//"	else if (vt_offset == 1) {vt += numeric_char_width;}\n"
"	texCoord = vt;\n"
"}\0";

template<>
const char* Graphics<Textbox, TextGraphicsCache>::fragment_code = "#version 330 core\n"
"in vec2 texCoord;\n "
"uniform sampler2D tex;\n"

"out vec4 FragColor;\n"

"void main()\n"
"{\n"
"	vec4 pointColor = texture(tex,texCoord);\n"
"	if(pointColor.a < .01) discard;"
"	FragColor = pointColor;\n"
//"	FragColor = vec4(0.,0.,0.,1.);\n"

" } ";
