/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_data.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayad <aayad@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/17 09:08:43 by aayad             #+#    #+#             */
/*   Updated: 2025/07/18 15:41:30 by aayad            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void init_fortex(t_fortex *fortex)
{
    fortex->NO = NULL;
    fortex->SO = NULL;
    fortex->WE = NULL;
    fortex->EA = NULL;
    fortex->F = 0;
    fortex->C = 0;
}
void    init_info_map(t_formap *formap)
{
    formap->map = NULL;
    formap->file = NULL;
    formap->path = NULL;
    formap->fd = 0;
    formap->count = 0;
    formap->HEI = 0;
    formap->WID = 0;
    formap->end_of_map = 0;
    formap->dir = 0;
    formap->x = 0;
    formap->y = 0;
}