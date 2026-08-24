/**
 * @file bannerload.h
 * @brief Decode GameCube RGB5A3 and indexed banner textures for previews.
 */
#ifndef GCMM_BANNERLOAD_H
#define GCMM_BANNERLOAD_H

#include <gccore.h>

/** Decode and draw a RGB5A3 save banner at a UI position. */
void DrawBannerRGBAt(const u16 *gamebanner, int x, int y, int scale);
/** Decode and draw an indexed save banner at a UI position. */
void DrawBannerCIAt(const u8 *gamebanner, const u16 *tlutbanner,
	int x, int y, int scale);

#endif /* GCMM_BANNERLOAD_H */
