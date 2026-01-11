#pragma once
#include "Module.h"

class ModuleRingBuffer : public Module
{
public:
	ModuleRingBuffer();
	~ModuleRingBuffer();
	bool init() override;
	void preRender() override;
	D3D12_GPU_VIRTUAL_ADDRESS allocBuffer(uint32_t size, uint32_t frameIndex, void** cpuWritePtr);

private:
	ComPtr<ID3D12Resource> uploadBuffer;
	BYTE* uploadData = nullptr;

	size_t head = 0;
	size_t tail = 0;
	size_t uploadMemorySize = 0;
	int currentFrame = 0;

	size_t allocatedInFrame[FRAMES_IN_FLIGHT] = { 0 };
};