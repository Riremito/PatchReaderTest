#include<stdio.h>
#include<vector>
#include"WzPatch.h"
#include<iostream>
#include<filesystem>
#pragma pack(push, 1)
/*
	16 bytes : WzPatch 0x1A 0x00000002
*/
typedef struct {
	BYTE header[7];
	BYTE b_1A;
	DWORD dw_02;
	DWORD checksum;
	BYTE data[1];
} WzPatchHeader;
/*
	zlib block?
*/
#pragma pack(pop)

bool checkHeader(WzPatchHeader *wz_patch_header) {
	if (memcmp(wz_patch_header->header, "WzPatch", 7) != 0 || wz_patch_header->b_1A != 0x1A || wz_patch_header->dw_02 != 0x02) {
		return false;
	}
	return true;
}


DWORD findHeader(BYTE *fd, DWORD file_size) {
	for (DWORD i = 1; i<file_size - 16; i++) {
		if (checkHeader((WzPatchHeader *)&fd[i])) {
			return i;
		}
	}
	return 0;
}


DWORD sbox[256] = { 0 };
void generateSbox() {
	for (DWORD dividend = 0; dividend < 256; dividend++) {
		DWORD remain = dividend << 24;
		for (DWORD bit = 0; bit < 8; bit++) {
			if (remain & 0x80000000) {
				remain = (remain << 1) ^ 0x04C11DB7;
			}
			else {
				remain = (remain << 1);
			}
		}
		sbox[dividend] = remain;
	}
}

DWORD getChecksum(BYTE *data, DWORD size) {
	DWORD checksum = 0;
	for (DWORD blockPos = 0; blockPos < size; blockPos++) {
		DWORD IndexLookup = (checksum >> 24) ^ data[blockPos];
		checksum = (checksum << 8) ^ sbox[IndexLookup];
	}
	return checksum;
}

int wmain(int argc, wchar_t *argv[]) {
	std::wstring patch_file_path;
	std::wstring file_name; // without ext.
	std::wstring file_name_dump; // without ext.

	if (2 <= argc) {
		patch_file_path = argv[1];
		size_t pos = patch_file_path.rfind(L"\\");
		if (pos == std::wstring::npos) {
			puts("file name err.");
			return 1;
		}
		file_name = &patch_file_path.c_str()[pos +1];
		wprintf(L"file = %s\n", file_name.c_str());
		pos = file_name.rfind(L".");
		if (pos == std::wstring::npos) {
			puts("file name err.");
			return 1;
		}
		file_name_dump = file_name.substr(0, pos) + L"_dump.patch";
		wprintf(L"dump = %s\n", file_name_dump.c_str());
	}
	else {
		return 0;
	}

	WzPatch wp(patch_file_path.c_str());
	if (!wp.Open()) {
		puts("open err.");
		return 1;
	}
	puts("opened.");
	DWORD file_size = wp.GetSize();
	void *file_data = wp.GetData();
	printf("file size = %d\n", file_size);
	WzPatchHeader *wz_patch_header = (WzPatchHeader *)file_data;
	if (!checkHeader(wz_patch_header)) {
		puts("header err.");
		puts("finding header...");
		BYTE *fd = (BYTE *)file_data;
		DWORD offset = findHeader(fd, file_size);
		if (offset == 0) {
			return 2;
		}
		wz_patch_header = (WzPatchHeader *)&fd[offset];
		file_size -= offset;
		printf(".patch offset = %08X\n", offset);
	}
	puts("header OK.");
	printf("WzPatch checksum = %08X\n", wz_patch_header->checksum);
	generateSbox();
	DWORD checksum = getChecksum(wz_patch_header->data, file_size - 16);
	printf("checksum = %08X\n", checksum);

	if (wz_patch_header->checksum != checksum) {
		puts("checksum err.");
		puts("checking data...");
		for (DWORD i = 1; i<60000; i++) {
			if (file_size - 16 < i) {
				return 3;
			}
			if (getChecksum(wz_patch_header->data, file_size - 16 - i) == wz_patch_header->checksum) {
				printf("garbage data size = %d\n", i);

				HANDLE hFile = CreateFileW(file_name_dump.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
				if (hFile == INVALID_HANDLE_VALUE) {
					puts("craete file err.");
					return 4;
				}
				DWORD dw = 0;
				WriteFile(hFile, (void *)wz_patch_header, file_size - i, &dw, NULL);
				CloseHandle(hFile);
				puts(".patch dump is genareted.");
				return 0;
			}
		}
	}

	return 0;
}