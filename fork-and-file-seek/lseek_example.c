#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static const int kBufSize = 64;

int OpenFile(const char* path, int flags, mode_t mode) {
  return open(path, flags, mode);
}

ssize_t ReadAt(int fd, char* buf, size_t count, off_t offset) {
  return pread(fd, buf, count, offset);
}

ssize_t WriteAt(int fd, const char* data, size_t count, off_t offset) {
  return pwrite(fd, data, count, offset);
}

off_t Seek(int fd, off_t offset, int whence) {
  return lseek(fd, offset, whence);
}

off_t CurrentOffset(int fd) {
  return lseek(fd, 0, SEEK_CUR);
}

ssize_t ReadFromCurrent(int fd, char* buf, size_t count) {
  return read(fd, buf, count);
}

void DemoLseek(int fd) {
  char buf[kBufSize];
  off_t pos;

  pos = Seek(fd, 0, SEEK_SET);
  printf("lseek SEEK_SET 0: offset = %ld\n", pos);
  memset(buf, 0, sizeof(buf));
  ReadFromCurrent(fd, buf, 5);
  printf("Read after SEEK_SET: \"%s\"\n", buf);

  pos = Seek(fd, 2, SEEK_CUR);
  printf("lseek SEEK_CUR +2: offset = %ld\n", pos);
  memset(buf, 0, sizeof(buf));
  ReadFromCurrent(fd, buf, 5);
  printf("Read after SEEK_CUR: \"%s\"\n", buf);

  pos = Seek(fd, -6, SEEK_END);
  printf("lseek SEEK_END -6: offset = %ld\n", pos);
  memset(buf, 0, sizeof(buf));
  ReadFromCurrent(fd, buf, 5);
  printf("Read after SEEK_END: \"%s\"\n", buf);

  printf("Current offset: %ld\n\n", CurrentOffset(fd));
}

void DemoPread(int fd) {
  char buf[kBufSize] = {0};
  ssize_t n = ReadAt(fd, buf, 5, 7);
  printf("pread 5 bytes at offset 7: \"%s\" (%zd bytes)\n", buf, n);
  printf("Offset after pread (unchanged): %ld\n\n", CurrentOffset(fd));
}

void DemoPwrite(int fd) {
  const char* patch = "LINUX";
  ssize_t w = WriteAt(fd, patch, strlen(patch), 7);
  printf("pwrite \"%s\" at offset 7 (%zd bytes written)\n", patch, w);
  printf("Offset after pwrite (unchanged): %ld\n\n", CurrentOffset(fd));
}

void PrintAll(int fd) {
  char buf[kBufSize] = {0};
  Seek(fd, 0, SEEK_SET);
  read(fd, buf, sizeof(buf) - 1);
  printf("Final file content: \"%s\"\n", buf);
}

int main() {
  const char* kText = "Hello, World! This is a test file.\n";
  printf("Original: %s\n", kText);
  int fd = OpenFile("testfile.txt", O_RDWR | O_CREAT | O_TRUNC, 0666);
  if (fd == -1) {
    perror("open");
    return -1;
  }

  write(fd, kText, strlen(kText));

  DemoLseek(fd);
  DemoPread(fd);
  DemoPwrite(fd);
  PrintAll(fd);

  close(fd);
  return 0;
}
