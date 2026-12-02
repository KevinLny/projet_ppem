/**
 * @file main.c
 * @brief Main entry point for the mandelbrot application.
 * @author K. Desnos
 * @date 2026.09.15
 */

#include <stdio.h>
#include <stdlib.h>

#include "md5.h"
#include "clock.h"
#include "yuvDisplay.h"
#include "mandelbrot.h"

#define MAX_ITER 75

int stopThreads = 0;

int main(int argc, char *argv[])
{
	printf("Mandelbrot project !\n");
	#if defined(_WIN32) || defined(__linux__ )
    // Initialize display
    yuvDisplayInit(0, DISPLAY_W, DISPLAY_H);
	#endif
    // Cumulative time and steps
    double cumulativeTime = 0;
    unsigned int cumulativeSteps = 0;

    unsigned int originIndex = 0;
    unsigned int destinationIndex = 1;

    // Allocate memory for the Mandelbrot set array
    unsigned int *mandelbrot_set = (unsigned int *)malloc(DISPLAY_W * DISPLAY_H * sizeof(unsigned int));
    if (mandelbrot_set == NULL)
    {
        fprintf(stderr, "Memory allocation failed for mandelbrot_set\n");
    }


    // Allocate memory for the YUV image
    unsigned char *yuv_image = (unsigned char *)malloc(DISPLAY_H * DISPLAY_W * 3 * sizeof(unsigned char));
    if (yuv_image == NULL)
    {
        fprintf(stderr, "Memory allocation failed for yuv_image\n");
    }

    while (!stopThreads)
    {
        // Get current origin and destination
        TrajectoryPoint *origin = &trajectory[originIndex];
        TrajectoryPoint *destination = &trajectory[destinationIndex];

		#if defined(_WIN32) || defined(__linux__ )
        // Reset timing for this waypoint segment.
        startTiming(0);
		#endif
        // Print the mandelbrot for the given waypoints
        unsigned int step;
        for (step = 0; step < destination->steps && !stopThreads; step++)
        {

            // Progression to next waypoint
            double ratio = (double)step / (double)destination->steps;

            // Compute current mandelbrot settings
            complex double center = (destination->center - origin->center) * ratio + origin->center;
            double delta = (destination->length - origin->length) * ratio + origin->length;
            double xMin = creal(center) - delta / 2;
            double xMax = creal(center) + delta / 2;
            double yMin = cimag(center) - delta / 2;
            double yMax = cimag(center) + delta / 2;

            // Compute mandelbrot
            fillMandelbrot(DISPLAY_H, DISPLAY_W, xMin, xMax, yMin, yMax, MAX_ITER, mandelbrot_set);

            // Compute MD5
            MD5_Update(DISPLAY_H * DISPLAY_W * sizeof(unsigned int), mandelbrot_set);

            // Display mandelbrot
            mandelbrotToYUV(mandelbrot_set, DISPLAY_H, DISPLAY_W, MAX_ITER, yuv_image);

			#if defined(_WIN32) || defined(__linux__ )
            yuvDisplay(0, yuv_image, yuv_image + DISPLAY_H * DISPLAY_W, yuv_image + (unsigned int)(1.5 * DISPLAY_H * DISPLAY_W));
			#endif
        }

        cumulativeSteps += step;

		#if defined(_WIN32) || defined(__linux__ )
		// Display clock
		unsigned int time = stopTiming(0);
		double elapsedSeconds = time / 1000000.0;
		cumulativeTime += elapsedSeconds;
		double fps = step / elapsedSeconds;
		double cumulativeFps = cumulativeSteps / cumulativeTime;
		printf("FPS: %.2f (global: %.2f)\n", fps, cumulativeFps);
		#else
		printf("Nb of frames processed: %d, global: %d\n", step, cumulativeSteps);
		#endif
        // Increment trajectory
        originIndex = (originIndex + 1) % trajectoryLength;
        destinationIndex = (destinationIndex + 1) % trajectoryLength;
    }

	#if defined(_WIN32) || defined(__linux__ )
    // Finalize display
    yuvFinalize(0);
	#endif
    free(mandelbrot_set);
    free(yuv_image);

    return 0;
}
