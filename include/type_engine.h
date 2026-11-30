/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   type_engine.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 15:11:55 by marvin            #+#    #+#             */
/*   Updated: 2026/10/10 15:11:55 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPE_ENGINE_H
# define TYPE_ENGINE_H

#include "type_scene.h"
#include "type_mlx.h"
#include "type_vec.h"

enum e_mode
{
	OBJ_M,
	CAM_M,
	LIGHT_M
};

typedef struct	s_selection
{
	enum e_mode	mode;
	void	*selection;
	void	(*display_options)(void *selection, int mode);
	//int		(*ask_for_selection_options)(void *selection, int mode);
}	t_selection;

typedef struct	s_engine
{
	t_scene		scene;
	t_mlx_img	cur;
	t_mlx_img	next;
	t_mlx		mlx;
	t_selection	selection;
}	t_engine;

#endif
