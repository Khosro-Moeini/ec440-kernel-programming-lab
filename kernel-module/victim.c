#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(void)
{
	char buf[] = "I am writing\n";
	int fd = open("victim_file.txt", O_RDWR);
	write(fd, buf, 13);
    printf("%s\n", buf);
	return 0;
}
