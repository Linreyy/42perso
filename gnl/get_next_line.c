/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maramos <maramos@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 12:47:12 by maramos           #+#    #+#             */
/*   Updated: 2026/12/16 16:59:31 by maramos          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*read_store(int fd, char *stock)
{
	char	*buffer;
	int		octets_lu;
	char	*temp;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	octets_lu = 1;
	while (ft_strchr(stock, '\n') == NULL && octets_lu > 0)
	{
		octets_lu = read(fd, buffer, BUFFER_SIZE);
		if (octets_lu == -1)
			return (NULL);
		buffer[octets_lu] = '\0';
		temp = ft_strjoin(stock, buffer);
		free(stock);
		stock = temp;
		if (!stock)
			return (free(buffer), NULL);
	}
	free (buffer);
	return (stock);
}

char	*extract_line(char *stock)
{
	int		linelen;
	char	*line;
	int		i;

	if (stock == NULL || stock[0] == '\0')
		return (NULL);
	linelen = 0;
	i = 0;
	while (stock[linelen] && stock[linelen] != '\n')
		linelen++;
	if (stock[linelen] == '\n')
		linelen++;
	line = malloc (sizeof(char) * (linelen + 1));
	if (!line)
		return (NULL);
	while (i < linelen)
	{
		line[i] = stock[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*clear_stock(char *stock, char *line)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (line[j])
		j++;
	while (stock[j])
	{
		stock[i] = stock[j];
		i++;
		j++;
	}
	stock[i] = '\0';
	return (stock);
}

char	*get_next_line(int fd)
{
	static char		*stock;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stock = read_store(fd, stock);
	if (!stock)
	{
		free(stock);
		stock = NULL;
		return (NULL);
	}
	line = extract_line(stock);
	if (!line)
	{
		free(stock);
		stock = NULL;
		return (NULL);
	}
	stock = clear_stock(stock, line);
	return (line);
}

/*int	main(void)
{
	int fd = open("text.txt", O_RDWR);
	char	*line;

	line = get_next_line(fd);
	//printf("%s\n", line);
	while (line != NULL)
	{
		printf("%s", line);
		line = get_next_line(fd);
	}
	printf("%s", line);
	close(fd);
	return (0);
}*/
