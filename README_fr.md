
## Construire la camera et ses vecteurs fondamentaux

la camera a : une origine O dans le monde (un point), et 3 vecteurs essentiels : forward right et up. (repere de la cam)

*forward est defini au depart.* c est un vecteur directionnel (normalisé ou à normaliser).

right est pour l'instant construit a partir de forward (a review) : on prend en ref *worldUp (0, 1, 0)* et on dit donc :

*R =  (F x worldUp) / ( || F x worldUp || )*

le produit vectoriel donne un resultat perpendiculaire aux deux entrees. R est donc perpendiculaire a F et a worldUp (donc au plan qui les uni)

On veut maintenant construire le vrai Up

*U = R x F* -> R et F sont deja normalises + R et F sont deja perpendiculaires entre eux donc pas besoin de diviser.
(rappel : || a x b || = || a || || b || sin(0), et sin vaut 1 puisque a et b perpendiculaires)

struct cam
{
	vec3 up;
	vec3 fwd;
	vec3 right;
	vec3 world_pos;
}

## Position du pixel normalisees

Pour un ecran, comment lancer des rayons dans le cadre de notre ecran ?
On a l'origine O de la cam et l'écran placé un peu plus loin.

Un rayon lancé depuis un point (ici point de fuite de la cam), c est O + at (origine O + un vecteur directionnel qu on multiplie t fois)

D'abord : on convertit les coordonnees pixels (i, j) en coordonnees dites normalisees entre 1 et -1 (0 est le centre de l ecran)

Rappel de la formule generale de changement d'intervalle :


Donc pour Px = -1 + (i - 0) . (1 -  -1)/(largeur - 0)

<=>  *Px = -1 + 2i / largeur*

et *Py​ = 1 − 2j / hauteur​*

## Intersection entre nos objets et le rayon cam

### le rayon cam

*D ​= forward + Px ​⋅ right + Py ​⋅ up*

*D<sup>normalise</sup> = D / || D ||*

-> D correspond au vecteur directionnel associe au pixel sur lequel on est.

on souhaite donc lancer un rayon depuis l'origine de la cam vers la direction D qu on a etablit.

![[Rayon lance dans un espace 3d equation#Formule]]

### nos objets : equations d appartenantce

#### Sphere

![[Sphere#Formule]]

### etablir les points communs / intersections entre rayon cam et objet

-> On remplace P dans les formules d appartenance a nos objets, par l equation de notre rayon cam, par exemple avec une sphere :

![[Sphere#Formule]]

et on a notre rayon cam qui vaut :

*O + tD*

pour etablir les points qui : appartiennent au rayons de la cam ET a la surface de la sphere, on remplace P par O + tD
:
- ||P - C||<sup>2</sup> = r<sup>2</sup>
- => *||O + tD - C||<sup>2</sup> = r<sup>2</sup> *

en developpant, on obtient une equation de la forme ax2 + bx + c = 0 avec :

a = ||D||<sup>2</sup> = $\vec{D}$  .  $\vec{D}$   -> = 1 (D normalise)
b = 2($\vec{OC}$  .  $\vec{D}$)
c = || $\vec{OC}$ ||<sup>2</sup> - r <sup>2</sup> = (O - C)  .  (O - C) - r x r

Rappel de la resolution d'une équation du 2nd degre : ![[Equations 2nd degre (delta)]]

-> de cette facon on peut etablir si un vecteur qui part de la cam (rayon) fait partie de la surface d un objet, par exemple d'une sphere, ou non / a 0, 1 ou 2 intersections avec la surface de la sphere ici (delta < 0 ; delta  == 0 ; delta > 0) avec les valeurs des points a ces intersections si il y en a.

## Etablir le niveau de lumiere pour notre pixel : reflechir notre rayon cam sur l'environnement, et comparer avec le rayon lumineux

on doit :
- comparer la normale de notre rayon a la surface a notre vecteur lumiere (normalise)
- etablir donc un pourcentage de "darkness" / brightness
- suivre notre rayon normal et etablir si de la lumiere supplementaire a ajouter / modifier



- `dot(normal, light_dir)` : proche de 1 si la lumière arrive face à la surface, proche de 0 si elle arrive en rasant, négatif si elle vient de derrière → on clamp à 0 avec `fmax`.

- **Ombres** : avant de compter la lumière, on lance un **rayon d'ombre** de `P` vers la lumière, et si ce rayon touche un autre objet avant d'atteindre la lumière, ce point est dans l'ombre (`diffuse = 0`).

-> donc : P + vec<sup>light</sup> * t  (avec une limite de t / ou un point precis d'ou la lumiere est emise ?, et on increase t petit a petit)

-> si hit anything (objet), alors ombre (donc noir / ambient lighting ?)
