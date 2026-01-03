#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <getopt.h>

static void	swap_int(int *a, int *b)
{
	int	c;

	c = *a;
	*a = *b;
	*b = c;
}

static void shuffle_array_int(int *array, size_t size)
{
	for (; size > 1; size--)
		swap_int(&array[rand() % size], &array[size - 1]);
}

static void print_help()
{
	printf(	"Usage: \033[3marg_gen [OPTIONS]\033[0m\n\n"
			"Options:\n"
			"\t-s {n}\t: size of the array\n"
			"\t-r\t: whether to shuffle the array\n"
			"\t-p {n}\t: random seed\n"
			"\t-d {n}\t: distance between elements\n"
			);
}

int main(int argc, char *const argv[])
{
	int				*array;
	unsigned int	size = 0;
	unsigned int	distance = 1;
	bool			shuffle = false;
	int				seed = 0;

	int opt;
	while ((opt = getopt(argc, argv, "s:d:rp:")) != -1)
	{
		switch(opt)
		{
			case 's': size = atoi(optarg); break;
			case 'd': distance = atoi(optarg); break;
			case 'r': shuffle = true; break;
			case 'p': seed = atoi(optarg); break;
			default: return (print_help(), 1);
		}
	}

	if (size == 0)
		return (print_help(), 1);
	srand(seed);
	
	if ((array = malloc(size * sizeof(int))) == NULL)
		return (1);

	if (distance > 1 && seed > 0)
	{
		array[0] = (rand() % (size / 2 * distance)) * -1;
		for (int i = 1; i < size; ++i)
			array[i] = array[i - 1] + (rand() % distance) + 1;
	}
	else
		for (int i = 0; i < size; ++i)
			array[i] = i;
	if (shuffle && seed > 0)
		shuffle_array_int(array, size);
	
	for (int i = 0; i < size; ++i)
		printf("%d ", array[i]);
	return (0);
}
