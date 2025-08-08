/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rardila- <rardila-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 08:45:36 by rardila-          #+#    #+#             */
/*   Updated: 2025/08/08 14:34:15 by rardila-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	decoder(int sig)
{
	static int	i = 7;
	static char	octet = 0;

	if (sig == SIGUSR2)
		octet = octet | (1 << i);
	i--;
	if (i == -1)
	{
		write(1, &octet, 1);
		i = 7;
		octet= 0;
	}
}

int	main(void)
{
	__pid_t				pid;

	pid = getpid();
	ft_printf("%i\n", pid);
	signal(SIGUSR1, decoder);
	signal(SIGUSR2, decoder);
	while (1)
		pause();
	return (0);
}