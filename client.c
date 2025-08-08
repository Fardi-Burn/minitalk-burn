/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rardila- <rardila-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 10:26:34 by rardila-          #+#    #+#             */
/*   Updated: 2025/08/08 14:35:42 by rardila-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	encoder(char octet, int pid)
{
	int	bite;

	bite = 7;
	while (bite >= 0)
	{
		if ((octet >> bite) & 1)
		{
			kill(pid, SIGUSR2);
		}
		else
			kill(pid, SIGUSR1);
		usleep(100);
		bite--;
	}
}

int	pid_read(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		if (!(s[i] > 47) && !(s[i] < 58))
		{
			ft_printf("Incorrect pid\n");
			return (1);
		}
		i++;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	int	i;
	int	pid;

	i = 0;
	if (argc != 3)
	{
		ft_printf("Usage error ./client <pid> <text>\n");
		return (0);
	}
	if (pid_read(argv[1]) == 1)
		return (1);
	pid = ft_atoi(argv[1]);
	while (argv[2][i])
	{
		encoder(argv[2][i], pid);
		i++;
	}
}
