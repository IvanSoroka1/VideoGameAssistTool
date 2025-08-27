#include "../../Imgui/imgui.h"
#include "../../Imgui/imgui_impl_win32.h"
#include "../../Imgui/imgui_impl_dx9.h"
//#include "Sync.h"
//#include "general.h"
#include "../../SDK/SDK.h"
#include "../../Features/Hotkeys.h"
//UINT SyncKey = 'F';
#include "EndScene.h"

extern float unitsBack;

UINT* keyToEdit = nullptr;

bool showWindow = true;

//CUSTOMVERTEX vertices[] = {
//	   { 100.f, 800.f, 0.f, D3DCOLOR_XRGB(255, 0, 0) },
//	   { 400.f, 350.f, 0.f, D3DCOLOR_XRGB(0, 255, 0) },
//	   { 1000.f, 1000.f, 0.f, D3DCOLOR_XRGB(0, 0, 255) },
//		{1500.f, 25.f, 0.f, D3DCOLOR_XRGB(0, 120, 120)}
//};

#define D3DFVF_CUSTOMVERTEX (D3DFVF_XYZ  | D3DFVF_DIFFUSE)

LPDIRECT3DVERTEXBUFFER9 g_pVB;
using namespace Hooks;

HRESULT __stdcall EndScene::Detour(IDirect3DDevice9* vDevice) {
	static bool initGui = false;

	if (!initGui) {
		HWND hWindow = FindWindowA("Valve001", nullptr);
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO();
		//io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
		ImGui_ImplWin32_Init(hWindow);
		ImGui_ImplDX9_Init(vDevice);
		initGui = true;
	}

	HRESULT hr;


	if (positions2D) {
		G::Draw.ReloadMatrix();
		int size = 0;
		for (int i = 0; i < Positions.size(); ++i) {
			Vector2D screen;
			if (GetVectorInScreenSpace(Positions[i], screen)) {
				positions2D[size++] = CUSTOMVERTEX{ (float)screen.x, (float)screen.y, 0.f, D3DCOLOR_XRGB(255, 0, 0) };
			}
		}
		if (size >= 1) {
			if (!g_pVB) {
				hr = vDevice->CreateVertexBuffer(5000 * sizeof(CUSTOMVERTEX), 0, D3DFVF_CUSTOMVERTEX, D3DPOOL_DEFAULT, &g_pVB, NULL);
				if (hr != D3D_OK)
					return hr;
			}
			// Lock the vertex buffer
			VOID* pVertices;
			hr = g_pVB->Lock(0, size*sizeof(CUSTOMVERTEX), (void**)&pVertices, 0);
			if (hr != D3D_OK)
				return hr;
			// Copy the vertices into the buffer
			memcpy(pVertices, positions2D, size * sizeof(CUSTOMVERTEX));
			// Unlock the vertex buffer
			g_pVB->Unlock();
			// Set the vertex buffer as the active stream source
			//IDirect3DVertexBuffer9* pPrevVB = NULL;
			//UINT prevStride = 0;
			//vDevice->GetStreamSource(0, &pPrevVB, 0, &prevStride);
			vDevice->SetStreamSource(0, g_pVB, 0, sizeof(CUSTOMVERTEX));
			// Set the vertex format
			vDevice->SetFVF(D3DFVF_CUSTOMVERTEX);
			//vDevice->SetRenderState(D3DRS_LINEWIDTH, 3.0f);
			DWORD colorwrite;
			//DWORD srgbwrite;
			vDevice->GetRenderState(D3DRS_COLORWRITEENABLE, &colorwrite);
			//vDevice->GetRenderState(D3DRS_SRGBWRITEENABLE, &srgbwrite);

			//fix drawing without calling engine functons/cl_showpos
			vDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 0xffffffff);
			//removes the source engine color correction
			//vDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, false);

			/*IDirect3DVertexDeclaration9* vertDec; IDirect3DVertexShader9* vertShader;
			vDevice->GetVertexDeclaration(&vertDec);
			vDevice->GetVertexShader(&vertShader);*/


			//vDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, true);
			vDevice->DrawPrimitive(D3DPT_LINESTRIP, 0, size - 1);
			if (speedShoting == false) {
				/*hr = vDevice->CreateVertexBuffer(2 * sizeof(CUSTOMVERTEX), 0, D3DFVF_CUSTOMVERTEX, D3DPOOL_DEFAULT, &g_pVB, NULL);
				if (hr != D3D_OK)
					return hr;*/
				// Lock the vertex buffer
				hr = g_pVB->Lock(0, 2 * sizeof(CUSTOMVERTEX), (void**)&pVertices, 0);
				if (hr != D3D_OK)
					return hr;
				// Copy the vertices into the buffer
				//memcpy(pVertices, positions2D, 2 * sizeof(CUSTOMVERTEX));
				Vector2D screen;
				CUSTOMVERTEX a[2];
				GetVectorInScreenSpace(myRocketSource, screen);
				a[0] = CUSTOMVERTEX{ screen.x, screen.y, 0.f, D3DCOLOR_XRGB(0, 255, 0) };
				GetVectorInScreenSpace(endPos, screen);
				a[1] = CUSTOMVERTEX{ screen.x, screen.y, 0.f, D3DCOLOR_XRGB(0, 255, 0) };

				memcpy(pVertices, a, 2 * sizeof(CUSTOMVERTEX));
				// Unlock the vertex buffer
				g_pVB->Unlock();
				// Set the vertex buffer as the active stream source
				//IDirect3DVertexBuffer9* pPrevVB = NULL;
				//UINT prevStride = 0;
				//vDevice->GetStreamSource(0, &pPrevVB, 0, &prevStride);
				vDevice->SetStreamSource(0, g_pVB, 0, sizeof(CUSTOMVERTEX));
				// Set the vertex format
				vDevice->SetFVF(D3DFVF_CUSTOMVERTEX);
				//vDevice->SetRenderState(D3DRS_LINEWIDTH, 3.0f);
				//DWORD srgbwrite;
				vDevice->GetRenderState(D3DRS_COLORWRITEENABLE, &colorwrite);
				//vDevice->GetRenderState(D3DRS_SRGBWRITEENABLE, &srgbwrite);

				//fix drawing without calling engine functons/cl_showpos
				vDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 0xffffffff);
				//removes the source engine color correction
				//vDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, false);

				/*IDirect3DVertexDeclaration9* vertDec; IDirect3DVertexShader9* vertShader;
				vDevice->GetVertexDeclaration(&vertDec);
				vDevice->GetVertexShader(&vertShader);*/


				//vDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, true);
				vDevice->DrawPrimitive(D3DPT_LINESTRIP, 0, 1);

				vDevice->SetRenderState(D3DRS_COLORWRITEENABLE, colorwrite);
			}
		}
	}
	//vDevice->SetStreamSource(0, pPrevVB, 0, prevStride);
	// Release the new vertex buffer
	//g_pVB->Release();
	//vDevice->SetRenderState(D3DRS_COLORWRITEENABLE, colorwrite);
	/*vDevice->SetRenderState(D3DRS_SRGBWRITEENABLE, srgbwrite);
	vDevice->SetVertexDeclaration(vertDec);
	vDevice->SetVertexShader(vertShader);*/



	if (showWindow) {
		ImGui_ImplDX9_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		//ImGui::ShowDemoWindow(&show_demo_window);

		ImGui::Begin("menu", &showWindow);
		if (ImGui::CollapsingHeader("Sync")) {
			ImGui::RadioButton("Quinting", (int*)&type, quint);
			ImGui::RadioButton("Triple", (int*)&type, triple);
			ImGui::RadioButton("Double", (int*)&type, doubling);
			//ImGui::RadioButton("auto detect", (int*)&type, autoDetect);
			//ImGui::Checkbox("Aim at crosshair position", &customRocketEndPos);
			ImGui::Checkbox("Stop in the air while quinting", &stopInAir);
		}
		if (ImGui::CollapsingHeader("SpeedShot")) {
			ImGui::SliderFloat("unitsBack", &unitsBack, 5.f, 45.f);
		}
		//ImGui::InputText("Speedshot key", SpeedShotKey, IM_ARRAYSIZE(SpeedShotKey));
		ImGui::Text("Speedshot key %c", hotKeys::SpeedShotKey);
		if (ImGui::Button("Edit key"))
			keyToEdit = &hotKeys::SpeedShotKey;
		ImGui::Text("Sync key %c", hotKeys::syncKey);
		if (ImGui::Button("Edit key"))
			keyToEdit = &hotKeys::syncKey;
		//ImGui::InputText("Sync key", syncKey, IM_ARRAYSIZE(SpeedShotKey));
		//ImGui::RadioButton("Double", &doubleSync)
		//ImGui::Checkbox("");
		ImGui::End();
		ImGui::Render();
		ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
	}


	return Table.Original<FN>(Index)(vDevice);
}

void EndScene::Initialize()
{
	XASSERT(Table.Initialize((const void*)g_Offsets.pD3DDevice) == FAILED_TO_INITIALIZE);
	XASSERT(Table.Hook(&Detour, Index) == FAILED_TO_HOOK);
}