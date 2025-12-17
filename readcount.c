#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int fd;
  char buf[100];
  int initial_count, final_count;
  
  printf("ReadCount Test Program\n");
  
  // Get initial read count
  initial_count = getreadcount();
  printf("Initial read count: %d\n", initial_count);
  
  // Create a test file (just for demonstration)
  fd = open("testfile", 0x200 | 0x002); // O_CREATE | O_RDWR
  if(fd < 0) {
    printf("Error: cannot create test file\n");
    exit(1);
  }
  
  // Write some data to read later
  write(fd, "This is a test file with exactly 100 bytes of data. We need to fill up space to reach 100 bytes.", 100);
  close(fd);
  
  // Open file for reading
  fd = open("testfile", 0);
  if(fd < 0) {
    printf("Error: cannot open test file for reading\n");
    exit(1);
  }
  
  // Read exactly 100 bytes
  int bytes_read = read(fd, buf, 100);
  printf("Read %d bytes from file\n", bytes_read);
  close(fd);
  
  // Get final read count
  final_count = getreadcount();
  printf("Final read count: %d\n", final_count);
  
  // Verify the increase
  int increase = final_count - initial_count;
  printf("Read count increased by: %d bytes\n", increase);
  
  if(increase >= 100) {
    printf("SUCCESS: Read count increased by at least 100 bytes\n");
  } else {
    printf("WARNING: Read count increase (%d) is less than expected (100)\n", increase);
  }
  
  // Clean up test file
  unlink("testfile");
  
  exit(0);
}
