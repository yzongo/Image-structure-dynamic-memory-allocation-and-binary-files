/*!
* \file image-proba.c
* \brief File implementing the function to read an image and estimate the probabilities
*/
#include <stdio.h>
#include "image-proba.h"
#include "image.h"

/*! \fn int readProbaFromFile(char* name, float pb[NBVALUES])
* \brief Read the square image made of values between 0 and NBVALUES -1, stored as short int.
* \param[in] name the name of the binary file to be read
* \param[out] pb the probabilities array
* \return int 1 if everything is ok, 0 otherwise
*/
int readProbaFromFile(const char* name, float pb[NBVALUES])
{
    ImageSquare *im = loadImageSquare(name);
    if (im == NULL) {
        fprintf(stderr, "Erreur : impossible de charger l'image %s\n", name);
        return 0;
    }

    /* 1. Tout mettre à 0 */
    for (unsigned int k = 0; k < NBVALUES; k++) {
        pb[k] = 0.0;
    }

    /* 2. compter le nombre d'apparition de chaque element */
    unsigned int side = getImageSideSize(im);
    for (unsigned int i = 0; i < side; i++) {
        for (unsigned int j = 0; j < side; j++) {
            uint16_t track = getPixel(im, i, j);
            /*S'assurer que tous les elements sont dans l'interval donné*/
            if (track >= NBVALUES) {
                fprintf(stderr, "Erreur : valeur %u hors bornes\n", track);
                freeImage(im);
                return 0;
            }
            pb[track]++;
        }
    }

    /* 3. normaliser : nombres d'apparitions ==> probabilités */
    float total = (float)side * side;
    for (unsigned int k = 0; k < NBVALUES; k++) {
        pb[k] /= total;
    }

    freeImage(im);      /* 4. libérer */
    return 1;           /* 5. succès */
}
