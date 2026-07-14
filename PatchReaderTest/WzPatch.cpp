#include"WzPatch.h"

WzPatch::WzPatch(const WCHAR *wPath) {
	input_file_path = wPath;
	input_file_handle = INVALID_HANDLE_VALUE;
	input_file_map = NULL;
	input_file_size = 0;
	input_file_size_high = 0;
	input_file_data = 0;
}

WzPatch::~WzPatch() {
	if (input_file_data) {
		UnmapViewOfFile(input_file_data);
	}
	if (input_file_map) {
		CloseHandle(input_file_map);
	}
	if (input_file_handle != INVALID_HANDLE_VALUE) {
		CloseHandle(input_file_handle);
	}
}

bool WzPatch::Open() {
	input_file_handle = CreateFileW(input_file_path.c_str(), GENERIC_READ, (FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE), NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (input_file_handle == INVALID_HANDLE_VALUE) {
		return false;
	}
	input_file_size = GetFileSize(input_file_handle, &input_file_size_high);
	if (input_file_size_high || input_file_size < 16) {
		return false;
	}
	input_file_map = CreateFileMappingW(input_file_handle, NULL, PAGE_READONLY, 0, 0, NULL);
	if (!input_file_map) {
		return false;
	}
	input_file_data = MapViewOfFile(input_file_map, FILE_MAP_READ, 0, 0, 0);
	if (!input_file_data) {
		return false;
	}
	return true;
}

void* WzPatch::GetData() {
	return input_file_data;
}

DWORD WzPatch::GetSize() {
	return input_file_size;
}