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

static int	hex_digit(uint8_t c)
{
	if (c >= '0' && c <= '9')
		return (c - '0');
	if (c >= 'a' && c <= 'f')
		return (c - 'a' + 10);
	if (c >= 'A' && c <= 'F')
		return (c - 'A' + 10);
	return (-1);
}

uint32_t	atoi_hex(const uint8_t *txt)
{
	uint32_t	i;
	uint32_t	nbr;
	int			digit;

	if (!txt)
		return (0);
	i = 0;
	nbr = 0;
	while ((txt[i] >= '\t' && txt[i] <= '\r') || txt[i] == ' ')
		i++;
	if (txt[i] == '0' && (txt[i + 1] == 'x' || txt[i + 1] == 'X'))
		i += 2;
	while ((digit = hex_digit(txt[i])) != -1)
	{
		nbr = (nbr << 4) | (uint32_t)digit;
		i++;
	}
	return (nbr & 0x00FFFFFFu);
}
