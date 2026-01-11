#pragma once
#include "Module.h"
#include "Model.h"
#include "DebugDrawPass.h"
#include "ImGuiPass.h"
#include "ImGuizmo.h"

class ModuleD3D12;

class Exercise6 : public Module
{
	struct PerInstance
	{
		Matrix modelMat;
		Matrix normalMat;

		PhongMaterialData material;
	};

	struct PerFrame
	{
		Vector3 L = Vector3::UnitX;
		float pad0;
		Vector3 Lc = Vector3::One;
		float pad1;
		Vector3 Ac = Vector3::Zero;
		float pad2;
		Vector3 viewPos = Vector3::Zero;
		float pad3;
	};

	struct Light
	{
		Vector3 L = Vector3::One * (-0.5f);
		Vector3 Lc = Vector3::One;
		Vector3 Ac = Vector3::One * (0.1f);
	};
public:
	Exercise6();
	~Exercise6();
	bool init() override;
	void preRender() override;
	void render() override;

private:
	ModuleD3D12* d3d12 = nullptr;

	ComPtr<ID3D12RootSignature>		rootSignature;
	ComPtr<ID3D12PipelineState>		pso;


	// ImGui
	std::unique_ptr<ImGuiPass>      imguiPass;
	std::unique_ptr<DebugDrawPass>  debugDrawPass;


	std::vector<float> fpsHistory;
	int fpsOffset = 0;
	int maxFPSHistory = 60;
	int lastMaxFPSHistory = maxFPSHistory;
	int sampler = 0;
	ImGuizmo::OPERATION gizmoOperation = ImGuizmo::TRANSLATE;

	bool showGrid = true;
	bool showAxis = true;
	bool showGuizmo = true;

	Model model;
	std::vector<ComPtr<ID3D12Resource>>	materialBuffers;
	Light                           light;

	void imGuiCommands();
	
	bool loadModel();
	bool createRootSignature();
	bool createPipelineStateObject();
};

