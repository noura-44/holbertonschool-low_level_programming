#include "main.h"

/**
 * read_textfile - Reads a text file and prints it
 * @filename: Name of the file
 * @letters: Number of bytes to read
 *
 * Return: Number of bytes printed, or 0 on failure
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	char *buffer;
	ssize_t r, w;

	if (filename == NULL)
		return (0);

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (0);

	buffer = malloc(letters);
	if (buffer == NULL)
	{
		close(fd);
		return (0);
	}

	r = read(fd, buffer, letters);
	if (r == -1)
	{
		free(buffer);
		close(fd);
		return (0);
	}

	w = write(STDOUT_FILENO, buffer, r);

	free(buffer);
	close(fd);

	if (w != r)
		return (0);

	return (w);
}
