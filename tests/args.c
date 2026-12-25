#include <stdio.h>

int	main(int argc, char **argv)
{
	int	i;

	printf("%d:", argc - 1);
	i = 1;
	while (i < argc)
		printf("[%s]", argv[i++]);
	printf("\n");
	return (0);
}
