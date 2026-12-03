/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   change_type.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 02:45:19 by marvin            #+#    #+#             */
/*   Updated: 2026/12/03 02:45:19 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "selection.h"

int	change_mode(t_engine *engine, enum e_type mode)
{
	engine->selection.mode = mode;
	init_selection(mode);
}

void	init_selection(enum e_type mode)
{
	// pour initialiser la selection apres changement de mode (ou a init prog)
	// init la selection pour OBJ_MODE CAM_MODE et LIGHT_MODE.
}
