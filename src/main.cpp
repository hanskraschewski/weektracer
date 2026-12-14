#include "testscenes.h"
#include "curves/sweeptest.h"

#include <iostream>
#include <SDL.h>
using namespace std;

int main(int argc, char** args) {

    // Pointers to our window and surface
	SDL_Surface* winSurface = NULL;
	SDL_Window* window = NULL;

	// Initialize SDL. SDL_Init will return -1 if it fails.
	if ( SDL_Init( SDL_INIT_EVERYTHING ) < 0 ) {
		cout << "Error initializing SDL: " << SDL_GetError() << endl;
		system("pause");
		// End the program
		return 1;
	} 

	// Create our window
	window = SDL_CreateWindow( "Example", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 1280, 720, SDL_WINDOW_SHOWN );

	// Make sure creating the window succeeded
	if ( !window ) {
		cout << "Error creating window: " << SDL_GetError()  << endl;
		system("pause");
		// End the program
		return 1;
	}

	// Get the surface from the window
	winSurface = SDL_GetWindowSurface( window );

	// Make sure getting the surface succeeded
	if ( !winSurface ) {
		cout << "Error getting surface: " << SDL_GetError() << endl;
		system("pause");
		// End the program
		return 1;
	}

	// Fill the window with a white rectangle
	SDL_FillRect( winSurface, NULL, SDL_MapRGB( winSurface->format, 255, 255, 255 ) );

	// Update the window display
	SDL_UpdateWindowSurface( window );

	// Wait
	system("pause");

	// Destroy the window. This will also destroy the surface
	SDL_DestroyWindow( window );

	// Quit SDL
	SDL_Quit();
	
	// End the program
	return 0;


    int i = 21;

    switch (i) {
        case 1: spheres();                  break;
        case 2: checkered_spheres();        break;
        case 3: strands();                  break;
        case 4: bezier_test();              break;
        case 5: curly_sphere();             break;
        case 6: earth();                    break;
        case 7: perlin_spheres();           break;
        case 8: quads();                    break;
        case 9: simple_light();             break;
        case 10: cornell_box();             break;
        case 11: cornell_smoke();           break;
        case 12: book2_final(1000, 10000, 50); break;
        case 13: curly_strands_showcase();  break;
        case 14: elliptic_sweep_test();      break;
        case 15: elliptic_rotation_debug();  break;
        case 16: circle_rotation_debug();    break;
        case 17: circular_sweep_test();      break;
        case 18: circular_ellipse_sweep_test(); break;
        case 19: constant_circular_ellipse_sweep_test(); break;
        case 20: elliptic_strand_caps_test(); break;
        case 21: elliptic_two_curve_rotation_test(); break;
        case 22: elliptic_flow_test(); break;
        case 23: elliptic_torus_test(); break;
    }
}