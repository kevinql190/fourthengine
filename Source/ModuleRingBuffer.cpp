#include "Globals.h"
#include "ModuleRingBuffer.h"

#include "Application.h"

// Mb = 2^20
#define UPLOAD_TOTAL_SIZE UINT(16 * (1 << 20))

ModuleRingBuffer::ModuleRingBuffer() : Module()
{
}

ModuleRingBuffer::~ModuleRingBuffer()
{
}

bool ModuleRingBuffer::init()
{
    ID3D12Device2* device = app->getD3D12()->getDevice();
    
	// Align to 256 bytes
    uploadMemorySize = alignUp(UPLOAD_TOTAL_SIZE, D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT);

	// Create upload buffer
    CD3DX12_HEAP_PROPERTIES uploadProps = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
    CD3DX12_RESOURCE_DESC uploadDesc = CD3DX12_RESOURCE_DESC::Buffer(uploadMemorySize);
    device->CreateCommittedResource(&uploadProps, D3D12_HEAP_FLAG_NONE, &uploadDesc, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&uploadBuffer));
	
    // Map upload buffer
	CD3DX12_RANGE readRange(0, 0);
    uploadBuffer->Map(0, &readRange, reinterpret_cast<void**>(&uploadData));

	// Initialize allocation tracking
    head = 0;
    tail = 0;
    for (int i = 0; i < FRAMES_IN_FLIGHT; ++i)
    {
        allocatedInFrame[i] = 0;
    }

	return true;
}


void ModuleRingBuffer::preRender()
{
    currentFrame = app->getD3D12()->getCurrentBackBufferIdx();

	tail = (tail + allocatedInFrame[currentFrame]) % uploadMemorySize; // Move tail forward
	allocatedInFrame[currentFrame] = 0; // Reset allocation for this frame
}

D3D12_GPU_VIRTUAL_ADDRESS ModuleRingBuffer::allocBuffer(uint32_t size, uint32_t frameIndex, void** cpuWritePtr)
{
    size = alignUp(size, D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT);

    assert(size <= uploadMemorySize && "Allocation larger than ring buffer");

    // Case 1: head >= tail (free space is at the end OR wrapped)
    if (head >= tail)
    {
        // Try to allocate at the end
        if (head + size <= uploadMemorySize)
        {
            *cpuWritePtr = uploadData + head;
            uint32_t offset = head;
            head += size;

            allocatedInFrame[frameIndex] += size;
            return uploadBuffer->GetGPUVirtualAddress() + offset;
        }
        // Try wrapping to 0
        else if (size <= tail)
        {
            head = 0;
            *cpuWritePtr = uploadData;
            allocatedInFrame[frameIndex] += size;
            head = size;

            return uploadBuffer->GetGPUVirtualAddress();
        }
        else
        {
            assert(false && "Ring buffer out of memory");
            return 0;
        }
    }
    // Case 2: head <= tail (free space is between head and tail)
    else
    {
        if (head + size <= tail)
        {
            *cpuWritePtr = uploadData + head;
            uint32_t offset = head;
            head += size;

            allocatedInFrame[frameIndex] += size;
            return uploadBuffer->GetGPUVirtualAddress() + offset;
        }
        else
        {
            assert(false && "Ring buffer out of memory");
            return 0;
        }
    }

    return 0;
}