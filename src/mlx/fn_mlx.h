/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fn_mlx.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 18:05:02 by marvin            #+#    #+#             */
/*   Updated: 2026/12/31 16:34:51 by grivault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FN_MLX_H
# define FN_MLX_H

# include "type_engine.h"

# define MOVE_STEP 1.0
# define ROT_ANGLE (5.0 * M_PI / 180.0)
# define RESIZE_STEP 0.5
# define MIN_DIM 0.1

void	swap_images(t_engine *engine);
void	my_pixel_put(t_mlx_img *img, t_vec2 pixel, int color);
int		mlx_render(void *data);
void	mlx_signals(t_engine *data);
int		translate_selected(t_engine *eng, int key);
int		rotate_selected(t_engine *eng, int key);
int		resize_selected(t_engine *eng, int key);
void	print_state(t_engine *eng, char *prefix);

#endif
