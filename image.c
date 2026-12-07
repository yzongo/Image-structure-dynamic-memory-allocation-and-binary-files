/*
// Created by mpressig on 03/11/2021.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include "image.h"

/*! \fn ImageSquare* createImageSquare(unsigned int length)
* \brief Allocate a square image structure and its fields. Initialize all pixel values to 0.
* \param[in] length the number of rows (and columns) of this image
* \return ImageSquare* the pointer on the new image structure
*/
ImageSquare* createImageSquare(unsigned int length)
{
    /* to be completed */
    int i;

    /* allocation de la nouvelle struture image */
    ImageSquare* newIm = (ImageSquare*)calloc(1, sizeof(ImageSquare));
    if (newIm == NULL) {
        printf("Probleme d'allocation memoire \n");
        exit(435);
    }
    /* Assignation de la taille de l'image */
    newIm->side_size = length;

    /* remplissage du tableau d'@ de pixel */
    newIm->rows = (uint16_t**)calloc(length, sizeof(uint16_t*));
    if (newIm->rows == NULL) {
        printf("Probleme d'allocation memoire du tableau de pixel\n");
        exit(435);
    }
    /* Assigne a chaque colone un nouveau tab de pixel */
    for (i = 0; i < length ; i++) {
        newIm->rows[i] = (uint16_t*)calloc(length, sizeof(uint16_t));
    }
    return newIm;
}

/*! \fn unsigned int getImageSideSize(const ImageSquare * im)
* \brief Returns the number of rows (or columns) of the square image
* \param[in] im a square image already allocated and filled
* \return unsigned int the length
*/
unsigned int getImageSideSize(const ImageSquare * im)
{
    /* to be completed */
    if (im == NULL) {
        printf("le parametre donné est incorrecte \n");
        return 0;
    }

    return im->side_size;
}


/*! \fn uint16_t getPixel(const ImageSquare * im, unsigned int row, unsigned int col)
* \brief Returns the pixel value indexed by a row and column number.
* \param[in] im a square image already allocated and filled
* \param[in] row the row index of the pixel
* \param[in] col the column index of the pixel
* \return uint16_t the pixel value
*/
 uint16_t getPixel(const ImageSquare * im, unsigned int row, unsigned int col)
{
    /* to be completed */
    if (im  == NULL) {
        printf("le parametre donner est incorrecte \n");
        return 0;
    }

    return im->rows[row][col];
}

/*! \fn void setPixel(ImageSquare * im, unsigned int row, unsigned int col, uint16_t pixval)
* \brief Set the pixel value indexed by a row and column number.
* \param[in,out] im a square image already allocated and filled
* \param[in] row the row index of the pixel
* \param[in] col the column index of the pixel
* \param[in] pixval the newvalue of the pixel
*/
 void setPixel(ImageSquare * im, unsigned int row, unsigned int col, uint16_t pixval)
{
    /* to be completed */
    if (im  == NULL) {
        printf("le parametre donner est incorrecte \n");
    }
    im->rows[row][col] = pixval;
}

/*! \fn void randomlyBinarize(ImageSquare * im)
* \brief Fill the image with pixel whose value is randomly either 0 either 1.
 * At the first call of randomlyBinarize, the random seed is initialized with the current time.
* \param[in,out] im a square image already allocated
* \return unsigned int the pixel value
*/
void randomlyBinarize(ImageSquare * im)
{
    /* to be completed */
    srand((unsigned int)time(NULL));

     int val;

    for (unsigned int i = 0; i < im->side_size; i++) {
        for (unsigned int j =0; j < im->side_size; j++) {
            val = rand()%2;
            setPixel(im,i,j,val);
        }
    }

}

/*! \fn void displayImageSquare(const ImageSquare * im)
* \brief Display on standard output as a matrix the image content
* \param[in] im a square image already allocated
*/
void displayImageSquare(const ImageSquare * im)
{
    /* to be completed */
    if (im == NULL) {
        printf("l'image n'est pas allouée \n");
    }
    for (unsigned int i = 0; i < im->side_size; i++) {
        for (unsigned int j =0; j < im->side_size; j++) {
            printf("%d",getPixel(im,i,j));
        }
        printf("\n");
    }
}
/*! \fn unsigned int getImageSideLengthFromFile(const char * filename)
* \brief Estimates the number row (and consequently columns) of the square image stored in a binary file.
 * A pixel is stored on 2 bytes and the file contents all rows consecutively
* \param[in] filename the name of the binary file to be read
* \return unsigned int side length of the square image
*/
unsigned int getImageSideLengthFromFile(const char * filename)
{
    FILE* f = fopen(filename, "rb");
    if (f == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier %s\n", filename);
        return 0;
    }

    if (fseek(f, 0, SEEK_END) != 0) {
        fprintf(stderr, "Erreur : fseek a échoué sur %s\n", filename);
        fclose(f);
        return 0;
    }

    long size = ftell(f);
    fclose(f);                       /* done with the file: release it now */

    if (size < 0 || size % sizeof(uint16_t) != 0) {
        fprintf(stderr, "Erreur : taille de fichier invalide (%ld octets)\n", size);
        return 0;
    }

    unsigned long nbPixels = size / sizeof(uint16_t);

    /* integer square root: largest side such that side*side <= nbPixels */
    unsigned int side = 0;
    while ((unsigned long)(side + 1) * (side + 1) <= nbPixels) {
        side++;
    }

    if ((unsigned long)side * side != nbPixels) {
        fprintf(stderr, "Erreur : %lu pixels, ce n'est pas un carré parfait\n", nbPixels);
        return 0;
    }

    return side;
}

/*! \fn ImageSquare * loadImageSquare(const char * filename)
* \brief Create an ImageSquare and fill it from file
* \param[in] filename the name of the binary file to be read
* \return ImageSquare* the pointer on the new filled image structure
*/
ImageSquare * loadImageSquare(const char * filename){
    unsigned int side = getImageSideLengthFromFile(filename);
    if (side == 0) return NULL;

    FILE *f = fopen(filename, "rb");
    if (f == NULL) return NULL;

    ImageSquare *im = createImageSquare(side);
    if (im == NULL) {
        fclose(f);
        return NULL;
    }

    uint16_t k;
    for (unsigned int i = 0; i < side; i++) {
        for (unsigned int j = 0; j < side; j++) {
            if (fread(&k, sizeof(uint16_t), 1, f) != 1) {
                /* file shorter than expected: clean up everything */
                freeImage(im);
                fclose(f);
                return NULL;
            }
            setPixel(im, i, j, k);
        }
    }

    fclose(f);
    return im;
}


/*! \fn void freeImage(ImageSquare * im)
* \brief deallocate memory of an ImageSquare and its fields
* \param[in] im  a imageSquare already allocated
*/
void freeImage(ImageSquare * im)
{
    /* to be completed */
    for (unsigned int i = 0; i < im->side_size; i++) {
        free(im->rows[i]);
    }
    free(im->rows);
    im->side_size = 0;
    free(im);
}