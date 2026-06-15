#include <iostream>
#include<fcntl.h>
#include<unistd.h>
#include <utility>
#include <cstring>

const int BUFFER_SIZE = 1024;
int CopyFile(const char src[], const char dest[]) {
	int src_open_flag, open_mode, src_fd;
	src_open_flag = O_RDONLY;
	open_mode = S_IWUSR | S_IRUSR | S_IWGRP | S_IRGRP | S_IWOTH | S_IROTH;
	
	src_fd = open(src, src_open_flag, open_mode);
	if (src_fd == -1) {
		std::cout << "Open " << src << " failed!! \n";
		return -1;
	}
	
	int dest_open_flag = O_WRONLY | O_TRUNC; 
	int dest_fd = open(dest, dest_open_flag, open_mode);
	int num_read = 0;
	char buffer[BUFFER_SIZE];
	while((num_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
		write(dest_fd, buffer, num_read);
	}
	
	close(src_fd);
	close(dest_fd);
	std::cout << "Copy " << src << " successfully!! \n";
	return 0;
}

int main(int argc, char* argv[]) {
	
	if (argc != 3) {
		std::cout << "Please enter ./exec_file src.xx dest.xx" << "\n";
		return -1;
	}
	else if (strcmp(argv[1], "--help") == 0) {
		std::cout << "Please enter ./exec_file src.xx dest.xx" << "\n";
		return 0;
	}
	else {
		return CopyFile(argv[1], argv[2]);
	}
	
}
