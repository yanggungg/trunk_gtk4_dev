#include <unistd.h>
#include <malloc.h>
#include <string.h>

#include <glib.h>

#include "nf_util_image_header.h"
#include "nf_param_app.h"
#include "fwup_host.h"

void nf_fw_imgh_print(image_header_t *img_header)
{
	g_print("==================================================================\n");
	g_message("ih_magic [%08x]", img_header->ih_magic);              /* Image Header Magic Number    */
	g_message("ih_hcrc  [%08x]", img_header->ih_hcrc);               /* Image Header CRC Checksum    */
	g_message("ih_time  [%08x]", img_header->ih_time);               /* Image Creation Timestamp     */
	g_message("ih_size  [%d]", fw_ntohl(img_header->ih_size));       /* Image Data Size              */
	g_message("ih_load  [%08x]", fw_ntohl(img_header->ih_load));     /* Data  Load  Address          */
	g_message("ih_ep    [%08x]", fw_ntohl(img_header->ih_ep));       /* Entry Point Address      */
	g_message("ih_dcrc  [%08x]", img_header->ih_dcrc);               /* Image Data CRC Checksum      */
	g_message("ih_os    [%x]", img_header->ih_os);                   /* Operating System             */
	g_message("ih_arch  [%x]", img_header->ih_arch);                 /* CPU architecture             */
	g_message("ih_type  [%x]", img_header->ih_type);                 /* Image Type                   */
	g_message("ih_comp  [%x]", img_header->ih_comp);                 /* Compression Type             */
	g_message("ih_name  [%s]", img_header->ih_name);                 /* Image Name                   */
	g_print("==================================================================\n");
}
