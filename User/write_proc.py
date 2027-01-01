def main():
    user_buffer = input("Type your message : ")
    with open("/proc/Shashudon_in_Linux", "w") as driver_handle:
        driver_handle.write(user_buffer + "\n")
        driver_handle.close()

    return

if __name__ == "__main__":
    main()
