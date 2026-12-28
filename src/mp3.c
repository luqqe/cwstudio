/*$I0 

    This file is part of CWStudio.

    Copyright 2026 Lukasz Komsta, SP8QED

    CWStudio is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    CWStudio is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with CWStudio. If not, see <http://www.gnu.org/licenses/>.

 */

#include "cwgen.h"


#ifdef HAVE_LAME_H
#include <lame.h>
#elif HAVE_LAME_LAME_H
#include <lame/lame.h>
#endif


/*
 =======================================================================================================================
    Write a sound sample to MP3 file. If filename is NULL, WAV file is written to stdout preserving the binary mode.
 =======================================================================================================================
 */
int cw_mp3out(const char *filename, cw_sample *sound, cw_param *param)
{
#if HAVE_LAME
        lame_t lame;
	int buffersize;
	unsigned char* mp3buffer = NULL;
	FILE *f;

  	if(filename != NULL)
	{
		if((f = fopen(filename, "wb+")) == NULL)
		{
			return(CWFOPEN);
		}
	}
	else
	{
#if _WIN32
		_setmode(_fileno(stdout), _O_BINARY);
#endif
		f = stdout;
	}

	if((lame = lame_init()) != NULL)
        {
	
        lame_set_in_samplerate(lame, sound->samplerate);
        lame_set_num_channels(lame, param->channels);
        //lame_set_brate(lame, 128);
	lame_set_VBR(lame,vbr_default);
        lame_set_quality(lame, 2);
	lame_set_mode(lame, param->channels == 1 ? MONO : JOINT_STEREO);

        lame_init_params(lame);

        buffersize = 1.25 * sound->length + 7200;
        mp3buffer = cw_malloc(buffersize);

        short *pcm = (short *)sound->data;

        int written = 0;

        if(param->channels == 1)
        {
            written = lame_encode_buffer(
                lame,
                pcm,
                pcm,
                sound->length,
                mp3buffer,
                buffersize
            );
        }
        else
        {
            written = lame_encode_buffer_interleaved(
                lame,
                pcm,
                sound->length,
                mp3buffer,
                buffersize
            );
        }

        if(written >= 0)
            fwrite(mp3buffer, 1, written, f);

        written = lame_encode_flush(
            lame,
            mp3buffer,
            buffersize
        );

        if(written > 0)
            fwrite(mp3buffer, 1, written, f);

        lame_close(lame);

    }


	if(filename != NULL)
	{
		if(fclose(f)) return(CWFCLOSE);
	}
	else
	{
		fflush(stdout);
#if _WIN32
		_setmode(_fileno(stdout), _O_TEXT);
#endif
	}

	cw_free(mp3buffer);
#endif
	return(CWOK);
}


