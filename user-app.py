def main():
    print("Hi from user-app")
    driver_module= open('/proc/my_ldd_driver')
    msg_from_kernel_space= driver_module.readline()
    print(msg_from_kernel_space)
    driver_module.close()
    return

main()