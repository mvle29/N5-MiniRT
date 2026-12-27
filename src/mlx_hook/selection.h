/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   selection.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 20:34:42 by marvin            #+#    #+#             */
/*   Updated: 2026/12/25 20:20:14 by grivault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef SELECTION_H
# define SELECTION_H

# include "type_selection.h"

# define MOVE_STEP 1.0
# define ROT_ANGLE 0.0872664626
# define RESIZE_STEP 0.5
# define MIN_DIM 0.1

void	init_selection(t_engine *engine);
int		change_mode(t_engine *engine, enum e_type mode);
void	print_mode_info(t_engine *engine);
int		iterate_selection(t_engine *engine);

int		cam_hook(int keycode, t_engine *engine);
int		obj_hook(int keycode, t_engine *engine);
int		light_hook(int keycode, t_engine *engine);
int		sphere_hook(int keycode, t_engine *engine);
int		plane_hook(int keycode, t_engine *engine);
int		cylinder_hook(int keycode, t_engine *engine);

int		move_cam(t_engine *engine, int keycode);
int		move_obj(t_engine *engine, int keycode);
int		move_light(t_engine *engine, int keycode);

int		rotate_cam(t_engine *engine, int keycode);
int		rotate_plane(t_engine *engine, int keycode);
int		rotate_cylinder(t_engine *engine, int keycode);

int		resize_sphere(t_engine *engine, int keycode);
int		resize_cylinder(t_engine *engine, int keycode);

#endif
