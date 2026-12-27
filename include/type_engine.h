/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   type_engine.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 15:11:55 by marvin            #+#    #+#             */
/*   Updated: 2026/12/25 20:37:30 by grivault         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPE_ENGINE_H
# define TYPE_ENGINE_H

#include "type_scene.h"
#include "type_mlx.h"
#include "type_vec.h"
#include "type_selection.h"

typedef struct	s_engine
{
	t_scene		scene;
	t_mlx_img	cur;
	t_mlx_img	next;
	t_mlx		mlx;
	//t_selection	selection;
	t_list		*sel_obj;
	t_list		*sel_light;
	int			needs_render;
}	t_engine;

#endif
