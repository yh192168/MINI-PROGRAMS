#include <stddef.h>
#include <stdint.h>

extern const uint8_t packed_payload_start[];
extern const uint8_t packed_payload_end[];
extern const uint64_t packed_payload_size;

static uint8_t expanded_image[65536];
static char memfd_name[] = "mini-shogi";
static char empty_path[] = "";
static char argv0[] = "mini-shogi";
static char *const child_argv[] = { argv0, 0 };
static char *const child_envp[] = { 0 };

static long syscall2(long number, long a1, long a2)
{
    long result;
    __asm__ volatile (
        "syscall"
        : "=a"(result)
        : "0"(number), "D"(a1), "S"(a2)
        : "rcx", "r11", "memory"
    );
    return result;
}

static long syscall3(long number, long a1, long a2, long a3)
{
    long result;
    __asm__ volatile (
        "syscall"
        : "=a"(result)
        : "0"(number), "D"(a1), "S"(a2), "d"(a3)
        : "rcx", "r11", "memory"
    );
    return result;
}

static long syscall5(long number, long a1, long a2, long a3, long a4, long a5)
{
    long result;
    register long r10 __asm__("r10") = a4;
    register long r8 __asm__("r8") = a5;
    __asm__ volatile (
        "syscall"
        : "=a"(result)
        : "0"(number), "D"(a1), "S"(a2), "d"(a3), "r"(r10), "r"(r8)
        : "rcx", "r11", "memory"
    );
    return result;
}

static int decompress_payload(const uint8_t *input, size_t input_size,
                              uint8_t *output, size_t output_size)
{
    size_t source = 0;
    size_t destination = 0;

    while (destination < output_size && source < input_size) {
        unsigned int flags = input[source++];

        for (unsigned int bit = 0; bit < 8 && destination < output_size; ++bit) {
            if (flags & (1u << bit)) {
                if (source >= input_size)
                    return 0;
                output[destination++] = input[source++];
            } else {
                unsigned int low;
                unsigned int high;
                unsigned int offset;
                unsigned int length;

                if (source + 1 >= input_size)
                    return 0;
                low = input[source++];
                high = input[source++];
                offset = low | ((high & 0xF0u) << 4);
                length = (high & 0x0Fu) + 3u;

                if (offset == 0 || offset > destination ||
                    destination + length > output_size)
                    return 0;

                for (unsigned int i = 0; i < length; ++i) {
                    output[destination] = output[destination - offset];
                    ++destination;
                }
            }
        }
    }
    return destination == output_size && source == input_size;
}

static int write_all(int fd, const uint8_t *data, size_t length)
{
    size_t sent = 0;

    while (sent < length) {
        long result = syscall3(1, fd, (long)(data + sent),
                               (long)(length - sent));
        if (result <= 0)
            return 0;
        sent += (size_t)result;
    }
    return 1;
}

int tiny_sfx_main(void)
{
    size_t compressed_size =
        (size_t)(packed_payload_end - packed_payload_start);
    size_t unpacked_size = (size_t)packed_payload_size;

    if (unpacked_size == 0 || unpacked_size > sizeof(expanded_image))
        return 1;
    if (!decompress_payload(packed_payload_start, compressed_size,
                            expanded_image, unpacked_size))
        return 1;

    /* Linux x86-64: memfd_create=319, execveat=322, AT_EMPTY_PATH=0x1000. */
    long fd = syscall2(319, (long)memfd_name, 0);
    if (fd < 0)
        return 1;
    if (!write_all((int)fd, expanded_image, unpacked_size))
        return 1;

    syscall5(322, fd, (long)empty_path, (long)child_argv,
             (long)child_envp, 0x1000);
    return 1;
}
