#pragma once

namespace tinygltf { class Model; class Material; }

struct BasicMaterialData
{
	XMFLOAT4 baseColor;
	BOOL	 hasColorTexture; // BOOL instead of bool to match HLSL 4 bytes bool
};

struct PhongMaterialData
{
	XMFLOAT4 diffuseColor;
	float    Kd;
	float    Ks;
	float    shininess;
	BOOL     hasDiffuseTex; // BOOL instead of bool to match HLSL 4 bytes bool
};

class Material
{
public:
	Material();
	~Material();

	enum Type
	{
		BASIC = 0,
		PHONG
	};

	void load(const tinygltf::Model& model, const tinygltf::Material& material, Type type, const char* basePath);

	Type						getMaterialType() const { return materialType; }
	const BasicMaterialData&	getBasicMaterial() const { _ASSERTE(materialType == BASIC); return data.basic; }
	const PhongMaterialData&	getPhongMaterial() const { _ASSERTE(materialType == PHONG); return data.phong; }
	ID3D12Resource*				getColorTexture() const { return colorTex.Get(); }

	D3D12_GPU_DESCRIPTOR_HANDLE getTextureGPUHandle() const { return textureGPUHandle; }

	void						setBasicMaterial(const BasicMaterialData& matData) { _ASSERTE(materialType == BASIC); data.basic = matData; }
	void						setPhongMaterial(const PhongMaterialData& matData) { _ASSERTE(materialType == PHONG); data.phong = matData; }

private:
	ComPtr<ID3D12Resource>		colorTex;
	D3D12_GPU_DESCRIPTOR_HANDLE textureGPUHandle;

	union
	{
		BasicMaterialData             basic;
		PhongMaterialData             phong;
	}							data;
	Type						materialType = BASIC;
};

