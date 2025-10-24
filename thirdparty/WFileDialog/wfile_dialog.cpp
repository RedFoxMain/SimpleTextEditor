#include "wfile_dialog.h"

WFileDialog* WFileDialog::instance = nullptr;
std::filesystem::path WFileDialog::m_file_path = "";
std::string WFileDialog::m_initial_dir = "";
const char* WFileDialog::m_filters = "All\0*.*\0";
int WFileDialog::m_filter_index = 1;

WFileDialog* WFileDialog::getInstance() {
	return (instance == nullptr) ? new WFileDialog() : instance;
}

bool WFileDialog::openFileDialog(HWND parent) {
	OPENFILENAME file = { 0 };
	TCHAR file_buffer[255] = { 0 };
	ZeroMemory(&file, sizeof(OPENFILENAME));
	file.lStructSize = sizeof(file);
	file.hwndOwner = parent;
	file.lpstrFile = file_buffer;
	file.nMaxFile = sizeof(file_buffer);
	file.lpstrFilter = m_filters;
	file.nFilterIndex = m_filter_index;
	file.lpstrFileTitle = NULL;
	file.nMaxFileTitle = 0;
	file.lpstrInitialDir = (!m_initial_dir.empty() ? m_initial_dir.c_str() : NULL);
	file.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	if (GetOpenFileName(&file) == TRUE) {
		m_file_path = std::filesystem::path(file_buffer);
		return true;
	}
	return false;
}

bool WFileDialog::openSaveFileDialog(HWND parent) {
	OPENFILENAME file = { 0 };
	TCHAR file_buffer[255] = { 0 };
	ZeroMemory(&file, sizeof(OPENFILENAME));
	file.lStructSize = sizeof(file);
	file.hwndOwner = parent;
	file.lpstrFile = file_buffer;
	file.nMaxFile = sizeof(file_buffer);
	file.lpstrFilter = m_filters;
	file.nFilterIndex = m_filter_index;
	file.lpstrFileTitle = NULL;
	file.nMaxFileTitle = 0;
	file.lpstrInitialDir = (!m_initial_dir.empty() ? m_initial_dir.c_str() : NULL);
	file.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	if (GetSaveFileName(&file) == TRUE) {
		m_file_path = std::filesystem::path(file_buffer);
		return true;
	}
	return false;
}

void WFileDialog::setInitialDir(const std::string& dir) {
	m_initial_dir = dir;
}

void WFileDialog::setFilters(const char* filters) {
	m_filters = filters;
}

void WFileDialog::setFilterIndex(int index) {
	m_filter_index = index;
}

std::filesystem::path WFileDialog::getFile() {
	return m_file_path;
}