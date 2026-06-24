from PIL import Image
import os

def flip_images_in_directory(input_directory, output_directory):
    """Flip all PNG images in the input directory horizontally and save them to the output directory."""
    # Ensure the output directory exists
    if not os.path.exists(output_directory):
        os.makedirs(output_directory)
        print(f"Created output directory: {output_directory}")
    else:
        print(f"Using existing output directory: {output_directory}")

    # Get a list of all files in the input directory
    files = os.listdir(input_directory)
    if not files:
        print(f"No files found in input directory: {input_directory}")
        return

    # Process each file
    for filename in files:
        # Check if the file is a PNG image
        if filename.lower().endswith(".png"):
            input_path = os.path.join(input_directory, filename)
            output_path = os.path.join(output_directory, filename)
            print(f"Processing image: {input_path}")
            try:
                with Image.open(input_path) as img:
                    # Flip the image horizontally
                    flipped = img.transpose(Image.FLIP_LEFT_RIGHT)
                    # Save the flipped image
                    flipped.save(output_path)
                    print(f"Saved flipped image to: {output_path}")
            except Exception as e:
                print(f"Error processing {input_path}: {e}")
        else:
            print(f"Skipping non-PNG file: {filename}")

def main():
    # Replace these paths with your actual input and output directories
    input_directory = r"C:\Users\Mypc\OneDrive\Desktop\my resources\right"
    output_directory = r"C:\Users\Mypc\OneDrive\Desktop\my resources\left"

    print(f"Input directory: {input_directory}")
    print(f"Output directory: {output_directory}")

    # Check if the input directory exists
    if not os.path.isdir(input_directory):
        print(f"Input directory does not exist: {input_directory}")
        return

    flip_images_in_directory(input_directory, output_directory)

if __name__ == "__main__":
    main()
