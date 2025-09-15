/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mohidbel <mohidbel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:10:01 by aayad             #+#    #+#             */
/*   Updated: 2025/09/15 11:05:30 by mohidbel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../cub3d.h"

void	safe_destroy_image(void *mlx, void **img)
{
	if (img && *img)
	{
		mlx_destroy_image(mlx, *img);
		*img = NULL;
	}
}
