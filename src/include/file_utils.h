#pragma once

char* read_file_into_string(const char* filepath);
int mkdir_p(const char* path);
void create_parent_directories(const char* file_path);
void copy_static_files(const char* src_dir, const char* dest_dir);
// Copies one file byte for byte. Returns 0 on success, -1 if either file can not be opened.
int copy_file(const char* src_path, const char* dest_path);
int check_path_type(const char* path);

