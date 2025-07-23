/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_parss.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:10:33 by aayad             #+#    #+#             */
/*   Updated: 2025/07/23 10:01:27 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

size_t  big_map_line(t_formap *formap, int r)
{
    size_t  big_line;

    big_line = ft_strlen(formap->file[r]);
    while (formap->file[r])
    {
        if (ft_strlen(formap->file[r]) > big_line)
            big_line = ft_strlen(formap->file[r]);
        r++;
    }
    return(big_line);
}
