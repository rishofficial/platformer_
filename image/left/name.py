import os

def rename_files_in_directory(directory):
    """Rename all PNG files in the directory by replacing spaces and parentheses with underscores."""
    
    # Get a list of all files in the directory
    files = os.listdir(directory)
    
    if not files:
        print(f"No files found in the directory: {directory}")
        return

    # Process each file
    for filename in files:
        # Check if the file is a PNG image
        if filename.lower().endswith(".png"):
            old_path = os.path.join(directory, filename)
            
            # Create new filename by replacing spaces and parentheses with underscores
            new_filename = filename.replace(" ", "_").replace("(", "_").replace(")", "_")
            new_path = os.path.join(directory, new_filename)
            
            # Rename the file
            try:
                os.rename(old_path, new_path)
                print(f"Renamed: {filename} -> {new_filename}")
            except Exception as e:
                print(f"Error renaming {filename}: {e}")
        else:
            print(f"Skipping non-PNG file: {filename}")

def main():
    # Replace this path with your actual directory
    directory = r"C:\Users\Mypc\OneDrive\Desktop\my resources\left"

    print(f"Directory: {directory}")

    # Check if the directory exists
    if not os.path.isdir(directory):
        print(f"Directory does not exist: {directory}")
        return

    rename_files_in_directory(directory)

if __name__ == "__main__":
    main()
