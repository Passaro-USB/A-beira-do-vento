#version 440 core

layout (location = 0) in vec2 position;

uniform float paralax_constants[256];
uniform vec4 transforms[256];
uniform uint ids[256]; 
uniform vec2 camera_pos;
uniform float height_to_width_ratio;

out vec2 texPos;
out vec2 rel_frag_pos;
out flat uint id;

void main() {
	id = ids[gl_InstanceID];
	vec4 aspect_factor = vec4(height_to_width_ratio, 1.0, height_to_width_ratio, 1.0);
	vec4 transform = (transforms[gl_InstanceID] - vec4(camera_pos / paralax_constants[gl_InstanceID], 0, 0)) * aspect_factor ;
	gl_Position = vec4(transform.xy + position * transform.zw, 0.0, 1.0);
	texPos = position * 0.5 + 0.5;
	rel_frag_pos = (transform.xy + position * transform.zw) * 0.5 + 0.5;
}
