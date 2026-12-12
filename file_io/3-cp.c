#include "main.h"
#include <stdio.h>

/**
 * close_file - Closes a file descriptor
 * @fd: File descriptor
 */
void close_file(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * copy_file - Copies file content
 * @from: Source file descriptor
 * @to: Destination file descriptor
 * @argv: Program arguments
 */
void copy_file(int from, int to, char **argv)
{
	char buffer[1024];
	ssize_t r;

	while ((r = read(from, buffer, 1024)) > 0)
	{
		if (write(to, buffer, r) != r)
		{
			dprintf(STDERR_FILENO,
				"Error: Can't write to %s\n", argv[2]);
			exit(99);
		}
	}

	if (r == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}
}

/**
 * main - Copies a file
 * @argc: Number of arguments
 * @argv: Program arguments
 *
 * Return: 0 on success
 */
int main(int argc, char **argv)
{
	int from, to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO,
			"Usage: cp file_from file_to\n");
		exit(97);
	}

	from = open(argv[1], O_RDONLY);
	if (from == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}

	to = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (to == -1)
	{
		dprintf(STDERR_FILENO,
			"Error: Can't write to %s\n", argv[2]);
		exit(99);
	}

	copy_file(from, to, argv);
	close_file(from);
	close_file(to);

	return (0);
}
