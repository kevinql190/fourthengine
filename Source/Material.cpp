#include "Globals.h"
#include "Material.h"

#include "Application.h"
#include "tiny_gltf.h"

Material::Material()
{
}
Material::~Material()
{
}

void Material::load(const tinygltf::Model& model, const tinygltf::Material& material, Type type, const char* basePath)
{
	materialType = type;

    BOOL hasColorTexture = FALSE;

    Vector4 color = Vector4(float(material.pbrMetallicRoughness.baseColorFactor[0]),
                             float(material.pbrMetallicRoughness.baseColorFactor[1]),
                             float(material.pbrMetallicRoughness.baseColorFactor[2]),
                             float(material.pbrMetallicRoughness.baseColorFactor[3]));
    

	// Load base color texture if present
    if (material.pbrMetallicRoughness.baseColorTexture.index >= 0)
    {
        const tinygltf::Texture& texture = model.textures[material.pbrMetallicRoughness.baseColorTexture.index];
        const tinygltf::Image& image = model.images[texture.source];
        if (!image.uri.empty())
        {
            colorTex = app->getResources()->createTextureFromFile(std::string(basePath) + image.uri);
            hasColorTexture = TRUE;
        }
    }

    if (materialType == BASIC)
    {
        data.basic.baseColor = color;
        data.basic.hasColorTexture = hasColorTexture;
    }
	if (materialType == PHONG)
	{
        data.phong.diffuseColor = color;
		data.phong.Kd = 1.0f;
		data.phong.Ks = 0.5f;
		data.phong.shininess = 32.0f;
		data.phong.hasDiffuseTex = hasColorTexture;
	}

    ModuleShaderDescriptors* descriptors = app->getShaderDescriptors();
    UINT textureTableDesc = descriptors->allocTable();
	textureGPUHandle = descriptors->getGPUDescriptorHandle(textureTableDesc, 0);
	if (colorTex)
	{
		descriptors->createTextureSRV(textureTableDesc, colorTex.Get(), 0);
	}
    else
    {
		descriptors->createNullTexture2DSRV(textureTableDesc, 0);
    }
}