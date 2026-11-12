struct _reent {
    /* 0x00 */ int _errno;
};

extern struct _reent* _impure_ptr;

int* __errno(void)
{
    return &_impure_ptr->_errno;
}
