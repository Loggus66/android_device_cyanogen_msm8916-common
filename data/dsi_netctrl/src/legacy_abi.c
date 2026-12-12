#include <string.h>

#include "ds_util.h"

size_t ds_memscpy(void *dest, size_t dst_size, const void *src, size_t copy_size)
{
  size_t min_size = (dst_size < copy_size) ? dst_size : copy_size;
  memcpy(dest, src, min_size);
  return min_size;
}
