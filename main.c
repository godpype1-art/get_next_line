#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

void	test_file(char *filename)
{
	int		fd;
	char	*line;
	int		count;

	printf("\n=== %s ===\n", filename);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
	{
		printf("ERROR: could not open file\n");
		return ;
	}
	count = 1;
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("line %d: [%s]\n", count++, line);
		free(line);
	}
	printf("line %d: [NULL]\n", count);
	close(fd);
}

int	main(void)
{
	// normal file
	test_file("test_normal.txt");

	// no newline at end
	test_file("test_nonl.txt");

	// empty lines
	test_file("test_empty_lines.txt");

	// single newline
	test_file("test_single_nl.txt");

	// empty file
	test_file("test_empty.txt");

	// very long line
	test_file("test_long.txt");

	// single char no newline
	test_file("test_single_char.txt");

	// only newlines
	test_file("test_only_newlines.txt");

	// invalid fd
	printf("\n=== invalid fd (-1) ===\n");
	printf("result: [%s]\n", get_next_line(-1));

	// stdin (comment out if you don't want to test it)
	// printf("\n=== stdin ===\n");
	// char *line = get_next_line(0);
	// printf("line: [%s]\n", line);
	// free(line);

	return (0);
}
