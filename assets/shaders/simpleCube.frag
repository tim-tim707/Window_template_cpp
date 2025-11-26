in vec3 worldPosition;
in vec2 passTexcoords;

out vec4 outColor;

const float GAMMA = 2.2;
const float INV_GAMMA = 1.0 / GAMMA;

vec3 linearTosRGB(vec3 color)
{
    return pow(color, vec3(INV_GAMMA));
}

vec3 toneMap(vec3 color)
{
    return linearTosRGB(color);
}

struct NormalInfo
{
    vec3 normal;
    vec3 tangent;
    vec3 bitangent;
};

NormalInfo getNormalInfo()
{
    vec2 uv = passTexcoords;

    vec2 uv_dx = dFdx(uv);
    vec2 uv_dy = dFdy(uv);

    if (length(uv_dx) <= 1e-2)
    {
        uv_dx = vec2(1.0, 0.0);
    }

    if (length(uv_dy) <= 1e-2)
    {
        uv_dy = vec2(0.0, 1.0);
    }

    vec3 t_ = (uv_dy.t * dFdx(worldPosition) - uv_dx.t * dFdy(worldPosition)) / (uv_dx.s * uv_dy.t - uv_dy.s * uv_dx.t);


    vec3 normal = normalize(cross(dFdx(worldPosition), dFdy(worldPosition)));
    vec3 tangent = normalize(t_ - normal * dot(normal, t_));
    vec3 bitangent = cross(normal, tangent);

    NormalInfo normalInfo;
    normalInfo.normal = normal;
    normalInfo.tangent = tangent;
    normalInfo.bitangent = bitangent;

    return normalInfo;
}

void main()
{
    vec4 baseColor;
    baseColor = vec4(0.7 * passTexcoords.x, 0.7 * passTexcoords.y, 0.7, 1.0);

    vec3 outgoingLight;
    outgoingLight = baseColor.rgb;
    outColor = vec4(toneMap(outgoingLight), baseColor.a);
}
