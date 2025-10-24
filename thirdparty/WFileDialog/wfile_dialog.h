#ifndef WINDOWS_FILE_DIALOG_H
#define WINDOWS_FILE_DIALOG_H

#include <Windows.h>
#include <filesystem>
#include <string>

class WFileDialog {
private:
	static WFileDialog* instance;
	static std::filesystem::path m_file_path;
	static std::string m_initial_dir;
	static const char* m_filters;
	static int m_filter_index;

public:
	static WFileDialog* getInstance();
	static bool openFileDialog(HWND parent = NULL);
	static bool openSaveFileDialog(HWND parent = NULL);
	static void setInitialDir(const std::string& dir);
	static void setFilters(const char* filters);
	static void setFilterIndex(int index);
	static std::filesystem::path getFile();
};
#endif // !WINDOWS_FILE_DIALOG_H