#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <fcntl.h>


int main(void) {

	char fileName[256];
	if (!fgets(fileName, sizeof(fileName), stdin)) {
		fprintf(stderr, "Error of read file name\n");
		return 1;
	}
	fileName[strcspn(fileName, "\n")] = '\0';

	int fd = open(fileName, O_RDONLY);
	if (fd == -1) {
		perror("open");
		return 1;
	}

	int pipefd1[2];
	if (pipe(pipefd1) == -1) {
		perror("pipefd1");
		return 1;
	}

	pid_t pid = fork();
	sleep(10);

	if (pid == -1) {
		perror("fork");
		return 1;
	}

	if (pid == 0) {
		close(pipefd1[0]);
		if (dup2(fd, 0) == -1) {
			perror("dup2 stdin");
			_exit(1);
		}
		if (fd != 0) {
			close(fd);
		}
		if (dup2(pipefd1[1], 1) == -1) {
			perror("dup2 stdout");
			_exit(1);
		}
		if (pipefd1[1] != 1) {
			close(pipefd1[1]);
		}
		char* argv[] = {"./child", NULL};
		execve("./child", argv, NULL);
		perror("execve");
		fflush(stderr);
		_exit(1);
	}

	close(pipefd1[1]);
	close(fd);

	char buf[256];
	ssize_t n;
	while ((n = read(pipefd1[0], buf, sizeof(buf))) > 0) {
		fwrite(buf, 1, n, stdout);
	}
	close(pipefd1[0]);

	int status;
	if (waitpid(pid, &status, 0) == -1) {
		perror("waitpid");
		return 1;
	}

	if (WIFEXITED(status) && WEXITSTATUS(status) == 2) {
		return 2;
	}

	return 0;
}
