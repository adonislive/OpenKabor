/* Functions no code calls. The import jumps of setsockopt (0x1003e37c) and getsockopt (0x1003e382) stand in the DLL between those rdp_resort 0x10034bc0
   brings (sendto, htonl) and those rdp_handle_data_recv 0x10035280 brings (ntohl, htons), but only rdp_create 0x10036540 and trace_send 0x10037fa0 after
   them use the two; and ntohl's jump (0x1003e388) stands before that of htons, though rdp_handle_data_recv brings htons first. So functions between them did.
   The linker drops them, so the DLL has no code of them; what they did beyond this, and their names, are not known. */
int __stdcall setsockopt(int, int, int, char *, int);
int __stdcall getsockopt(int, int, int, char *, int *);
unsigned long __stdcall ntohl(unsigned long);

int __cdecl unused_0x1003e37c(int socket, int option, int value)
{
    return setsockopt(socket, 0xffff, option, (char *)&value, sizeof(value));
}

int __cdecl unused_0x1003e382(int socket, int option, int *value)
{
    int length = sizeof(*value);
    return getsockopt(socket, 0xffff, option, (char *)value, &length);
}

unsigned long __cdecl unused_0x1003e388(unsigned long value)
{
    return ntohl(value);
}
