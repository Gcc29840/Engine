#version 410

in vec4 vPosition;
in vec3 vNormal;

uniform vec3 CameraPosition;

uniform vec3 LightDirection;
uniform vec3 LightColour;
uniform vec3 AmbientColour;

uniform vec3 Ka;
uniform vec3 Kd;

uniform vec3 Ks;
uniform float SpecularPower;

out vec4 FragColour;

void main() {

	vec3 N = normalize(vNormal);
	vec3 L = normalize(LightDirection);

	float lambertTerm = max(0, min(1, dot(N, -L)));

	vec3 V = normalize(CameraPosition - vPosition.xyz);
	vec3 R = reflect( L, N );

	float specularTerm = pow(max(0, dot( R, V)), SpecularPower);

	vec3 diffuse = LightColour * Kd * lambertTerm;
	vec3 ambient = AmbientColour * Ka;
	vec3 specular = LightColour * Ks * specularTerm;

	FragColour = vec4(ambient + diffuse + specular, 1);
}