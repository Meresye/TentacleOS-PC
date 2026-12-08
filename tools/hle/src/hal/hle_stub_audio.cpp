// Copyright (c) 2025 HIGH CODE LLC
//
// TentacleOS is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// TentacleOS is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with TentacleOS. If not, see <https://www.gnu.org/licenses/>.

#include "audio_i2s.h"

void audio_i2s_bind_controls(const board_control_ops_t *ops) { (void)ops; }
esp_err_t audio_i2s_init(void) { return ESP_ERR_NOT_SUPPORTED; }
void audio_i2s_set_volume(uint8_t pct) { (void)pct; }
esp_err_t audio_i2s_play_song(const audio_note_t *notes, int count, float amp)
{ (void)notes; (void)count; (void)amp; return ESP_ERR_NOT_SUPPORTED; }
esp_err_t audio_i2s_play_song_cb(const audio_note_t *notes, int count, float amp,
                                  audio_song_progress_cb_t cb, void *ctx)
{ (void)notes; (void)count; (void)amp; (void)cb; (void)ctx; return ESP_ERR_NOT_SUPPORTED; }
esp_err_t audio_i2s_play_tone(float freq_hz, int dur_ms, float amp)
{ (void)freq_hz; (void)dur_ms; (void)amp; return ESP_ERR_NOT_SUPPORTED; }
esp_err_t audio_i2s_play_pcm(const int16_t *pcm, size_t n_samples, uint32_t sample_rate)
{ (void)pcm; (void)n_samples; (void)sample_rate; return ESP_ERR_NOT_SUPPORTED; }
esp_err_t audio_i2s_mic_record(int16_t *out, size_t max_samples, uint32_t sample_rate,
                               size_t *out_captured, audio_mic_level_cb_t cb, void *ctx)
{ (void)out; (void)max_samples; (void)sample_rate; if (out_captured) *out_captured = 0; (void)cb; (void)ctx; return ESP_ERR_NOT_SUPPORTED; }
esp_err_t audio_i2s_mic_stream_start(uint32_t sample_rate)
{ (void)sample_rate; return ESP_ERR_NOT_SUPPORTED; }
int audio_i2s_mic_stream_read(int16_t *buf, int max_samples)
{ (void)buf; (void)max_samples; return 0; }
void audio_i2s_mic_stream_stop(void) {}
esp_err_t audio_i2s_stream_start(uint32_t sample_rate)
{ (void)sample_rate; return ESP_ERR_NOT_SUPPORTED; }
int audio_i2s_stream_write(const int16_t *pcm, int n_samples)
{ (void)pcm; (void)n_samples; return -1; }
void audio_i2s_stream_stop(void) {}
void audio_play_chime(void) {}
void audio_click(void) {}