#include "Default2d.hpp"

template<>
const char* Graphics<GameObject, Default2dCache>::vertex_code = "\n"
"#version 330 core\n"
"layout (location = 0) in vec3 pos;\n"
"layout (location = 1) in vec2 vt;\n"


"uniform mat4 position_matrix;\n"
"uniform float scale;\n"

"out vec2 texCoord;\n"

"void main()\n"
"{\n"
"   gl_Position = position_matrix * vec4(pos.x*position_matrix[3][3]*scale, pos.y*position_matrix[3][3]*scale, 0., 1.0);\n"
"	texCoord = vt;\n"
"}\0";
template<>
const char* Graphics<GameObject,Default2dCache>::fragment_code = "#version 330 core\n"
"in vec2 texCoord;\n "
"uniform sampler2D tex;\n"

"out vec4 FragColor;\n"

"void main()\n"
"{\n"
"	vec4 tex_color = texture(tex,texCoord);\n"
"	if(tex_color.w == 0.) discard;\n"
"	FragColor = tex_color;\n"
//"	FragColor = vec4(0.,0.,0.,1.);\n"
" } ";
