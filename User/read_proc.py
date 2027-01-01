def main():
    driver_handle = open('/proc/My_LKM_in_Linux')
    read_buffer_from_kernel = driver_handle.readline()
    print(read_buffer_from_kernel)
    driver_handle.close()
    return

if __name__ == "__main__":
  main()
