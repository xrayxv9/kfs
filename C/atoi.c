#include "multiboot.h"

int	atoi(uint8_t *txt)
{
	int	i;
	int	sign;
	int	nbr;

	i = 0;
	sign = 1;
	nbr = 0;
	while ((txt[i] >= '\t' && txt[i] <= '\r') || txt[i] == ' ')
		i++;
	if (txt[i] == '-' || txt[i] == '+')
	{
		if (txt[i] == '-')
			sign *= -1;
		i++;
	}
	while (txt[i] >= '0' && txt[i] <= '9')
	{
		nbr = 10 * nbr + (txt[i] - '0');
		i++;
	}
	return (nbr * sign);
}
