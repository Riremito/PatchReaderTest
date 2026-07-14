#ifndef __WZPATCH_H__
#define __WZPATCH_H__

#include<Windows.h>
#include<string>

class WzPatch {
private:
	std::wstring input_file_path;
	HANDLE input_file_handle;
	HANDLE input_file_map;
	void *input_file_data;
	DWORD input_file_size;
	DWORD input_file_size_high;
public:
	WzPatch(const WCHAR *wPath);
	~WzPatch();
	bool Open();
	void* GetData();
	DWORD GetSize();
};

#endif