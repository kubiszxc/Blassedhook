#include "features.h"

#include "utilities/draw.h"

#include "core/variables.h"
#include "core/menu.h"

#include "features/visuals.h"

#include "core/interfaces.h"

#include "sdk/interfaces/iengineclient.h"
#include "sdk/interfaces/cgameentitysystem.h"
#include "sdk/datatypes/usercmd.h"
#include "sdk/entity.h"

#include <features/visuals/esp.h>
#include "resources/smallest_pixel.h"

bool F::Setup()
{
	

	if (!VISUALS::Setup())
	{
		L_PRINT(LOG_ERROR) << CS_XOR("failed to setup visuals");
		return false;
	}

	return true;
}

void F::Destroy()
{
	VISUALS::OnDestroy();
}

void F::OnPresent()
{
    if (!D::bInitialized)
        return;

	ImFontConfig cfg;
	auto io = ImGui::GetIO();

	ImFont* font = io.Fonts->AddFontFromMemoryCompressedTTF(
		smallest_pixel_compressed_data,
		smallest_pixel_compressed_size,
		10.0f,
		&cfg,
		io.Fonts->GetGlyphRangesCyrillic()
	);

    D::NewFrame();
    {
        MENU::Render();
		F::VISUALS::ESP::Render(font);
    }
    D::Render();
}

void F::OnFrameStageNotify(int nStage)
{
	F::VISUALS::OnFrame(nStage);
}

bool F::OnDrawObject(void* pAnimatableSceneObjectDesc, void* pDx11, CMeshData* arrMeshDraw, int nDataCount, void* pSceneView, void* pSceneLayer, void* pUnk, void* pUnk2)
{
	return VISUALS::OnDrawObject(pAnimatableSceneObjectDesc, pDx11, arrMeshDraw, nDataCount, pSceneView, pSceneLayer, pUnk, pUnk2);
}