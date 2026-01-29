#include "pch.h"

#include <sstream>

#include "FunctionPanelDialog_CH.h"
#include "ChangeResCl_CH.h"
#include "CGui_ch.h"
#include "MCInput_CH.h"
#include "SysIsMetric_ch.h"
#include "AfxUtils_CH.h"

#include "ControllersThunk.h"
#include "Applet.h"

#include "Observable/UiManager.h"
#include "Observable/PartItem.h"
#include "CHook.h"
#include "../TrainingSupport3idm.Res/resource.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

namespace TrainingSupport3idm::AddIn {

#pragma region Construction

Applet::Applet()
	: m_PartsFolder(L"")
{
}

Applet::~Applet()
{
}

#pragma endregion

#pragma region Public Methods

int Applet::Run()
{
	// Must call this prior to accessing any Resources in the C-Hook DLL!
	ChangeResCl res(GetAddInResourceHandle());
	const auto hModule = GetAddInModuleHandle();

	// Load the Controllers DLL.
	ControllersThunk thunk(hModule);

	// Pass the current state to the ManagedUI.
	thunk.SetupMastercamConfiguration(::IsMetric() == true, tol);

	// Setup the panel manager and controller.
	IManagedViewControllerPtr spController{ thunk.ViewControllerFactory(typeid(Observable::IUiManager)) };

	CString caption;
	caption.LoadString(GetAddInResourceHandle(), IDS_HOST_DIALOG_CAPTION);

	m_spDialog = std::make_unique<FunctionPanelDialog>(spController, GetAddInResourceHandle(), caption, IDD_TRAININGSUPPORT3IDM_WPF_HOST, ::get_MainFrame());

	// Create the UiManager
	m_State = AppletState::Continue;
	m_spManager = UiManagerFactory();

	// Set initial parts folder
	CString sharedDir = GetApp()->GetDir(APP_DIR_SHARED);
	std::filesystem::path partsPath(static_cast<LPCTSTR>(sharedDir));
	partsPath /= L"TrainingSupport";

	// Create if doesn't exist
	if (!std::filesystem::exists(partsPath))
	{
		std::filesystem::create_directories(partsPath);
	}

	m_PartsFolder = partsPath.wstring();
	m_spManager->SetPartsFolder(m_PartsFolder.c_str());

	// Load initial parts
	LoadParts();

	spController->SetNativeModel(m_spManager);
	m_spDialog->CreateFunctionPanelDialog();

	bool succf = true;
	int returnValue = MC_ERROR;
	MCEvent event;

	// Start with desired event and entity mask.
	constexpr long entityMask = 0x00;
	constexpr long eventMask = EM_Notify | EM_FunctionPanel;

	// Start the main event processing loop.
	while (m_State != AppletState::Exit)
	{
		// Get event.
		returnValue = get_event(nullptr, &event, eventMask, entityMask, ALIVE_BIT, &succf);
		if (returnValue == MC_EXITFUNC)
		{
			m_State = AppletState::Exit;
		}
		else if (returnValue == MC_ESCAPE)
		{
			m_State = AppletState::Exit;
			continue;
		}
	}

	if (!m_spDialog->DestroyFunctionPanelDialog())
	{
		return MC_ERROR;
	}

	return MC_NOERROR;
}

#pragma endregion

#pragma region Command & Event Handlers

void Applet::OnOpenCommand()
{
	// Find the selected part
	auto& parts = m_spManager->GetParts();
	for (size_t i = 0; i < parts.GetCount(); ++i)
	{
		auto part = parts.GetAt(i);
		if (part && part->GetIsSelected())
		{
			auto filePath = part->GetFilePath();
			if (filePath && wcslen(filePath) > 0)
			{
				// Open the file (replaces current document)
				if (DoFileOpen(filePath, false))
				{
					m_spManager->SetStatusText(L"File opened successfully");
					// Exit the panel after opening
					m_State = AppletState::Exit;
					PostPanelMessage(PanelMessage::Command);
				}
				else
				{
					m_spManager->SetStatusText(L"Failed to open file");
				}
			}
			return;
		}
	}
	m_spManager->SetStatusText(L"No part selected");
}

void Applet::OnImportCommand()
{
	// Find the selected part
	auto& parts = m_spManager->GetParts();
	for (size_t i = 0; i < parts.GetCount(); ++i)
	{
		auto part = parts.GetAt(i);
		if (part && part->GetIsSelected())
		{
			auto filePath = part->GetFilePath();
			if (filePath && wcslen(filePath) > 0)
			{
				// Import/merge the file into current document
				// Using DoFileOpen with true to keep current file and merge
				if (DoFileOpen(filePath, true))
				{
					RepaintGraphics(true);
					m_spManager->SetStatusText(L"File imported successfully");
				}
				else
				{
					m_spManager->SetStatusText(L"Failed to import file");
				}
			}
			return;
		}
	}
	m_spManager->SetStatusText(L"No part selected");
}

void Applet::OnRefreshCommand()
{
	LoadParts();
}

void Applet::OnBrowseFolderCommand()
{
	// Use folder browser dialog
	CFolderPickerDialog dlg(m_PartsFolder.c_str(), 0, nullptr);
	if (dlg.DoModal() == IDOK)
	{
		m_PartsFolder = dlg.GetPathName().GetString();
		m_spManager->SetPartsFolder(m_PartsFolder.c_str());
		LoadParts();
	}
}

void Applet::OnCloseCommand()
{
	m_State = AppletState::Exit;
	PostPanelMessage(PanelMessage::Command);
}

#pragma endregion

#pragma region Private Methods

void Applet::PostPanelMessage(PanelMessage message) const
{
	::PostMessage(NULL, MC_FUNCTIONPANEL_MSG, static_cast<WPARAM>(message), 0);
}

Observable::IUiManagerPtr Applet::UiManagerFactory()
{
	const auto spManager = std::make_shared<Observable::UiManager>();

	// Wire up Commands
	m_CommandHandler.AddOnExecuteAction(spManager->OpenCommand(), [this] { OnOpenCommand(); });
	m_CommandHandler.AddOnExecuteAction(spManager->ImportCommand(), [this] { OnImportCommand(); });
	m_CommandHandler.AddOnExecuteAction(spManager->RefreshCommand(), [this] { OnRefreshCommand(); });
	m_CommandHandler.AddOnExecuteAction(spManager->BrowseFolderCommand(), [this] { OnBrowseFolderCommand(); });
	m_CommandHandler.AddOnExecuteAction(spManager->CloseCommand(), [this] { OnCloseCommand(); });

	return spManager;
}

void Applet::LoadParts()
{
	m_spManager->SetIsLoading(true);
	m_spManager->SetStatusText(L"Loading parts...");
	m_spManager->GetParts().Clear();

	if (m_PartsFolder.empty())
	{
		m_spManager->SetStatusText(L"Folder not found");
		m_spManager->SetIsLoading(false);
		return;
	}

	std::filesystem::path fsPath(m_PartsFolder);
	if (!std::filesystem::exists(fsPath))
	{
		m_spManager->SetStatusText(L"Folder not found");
		m_spManager->SetIsLoading(false);
		return;
	}

	// Supported extensions
	std::vector<std::wstring> supportedExtensions = {
		L".mcam", L".mcam-doc", L".step", L".stp", L".iges", L".igs",
		L".x_t", L".x_b", L".sat", L".sldprt", L".sldasm",
		L".stl", L".3dm", L".dxf", L".dwg"
	};

	int count = 0;
	for (const auto& entry : std::filesystem::recursive_directory_iterator(fsPath))
	{
		if (entry.is_regular_file())
		{
			auto ext = entry.path().extension().wstring();
			std::transform(ext.begin(), ext.end(), ext.begin(), ::towlower);

			bool isSupported = std::find(supportedExtensions.begin(), supportedExtensions.end(), ext) != supportedExtensions.end();
			if (isSupported)
			{
				auto part = std::make_shared<Observable::PartItem>();
				part->SetFileName(entry.path().filename().wstring().c_str());
				part->SetFilePath(entry.path().wstring().c_str());
				part->SetFileType(ext.c_str());
				part->SetIsSelected(false);

				m_spManager->GetParts().Add(part);
				count++;
			}
		}
	}

	CString statusText;
	statusText.Format(L"%d part(s) found", count);
	m_spManager->SetStatusText(statusText);
	m_spManager->SetIsLoading(false);
}

#pragma endregion

}
