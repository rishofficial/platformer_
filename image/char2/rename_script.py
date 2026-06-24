from PIL import Image
import os

def flip_image_left_right(input_dir, output_dir):
    """
    Flips all images in the input directory horizontally (left-right) 
    and saves them to the output directory.

    Args:
        input_dir: The path to the directory containing the images.
        output_dir: The path to the directory where flipped images will be saved.
    """

    if not os.path.exists(output_dir):
        os.makedirs(output_dir)

    for filename in os.listdir(input_dir):
        if filename.endswith((".png", ".jpg", ".jpeg", ".bmp", ".gif")):  # Add other image formats if needed
            try:
                img_path = os.path.join(input_dir, filename)
                img = Image.open(img_path)

                # Flip the image horizontally
                flipped_img = img.transpose(Image.Transpose.FLIP_LEFT_RIGHT)

                # Save the flipped image to the output directory
                output_path = os.path.join(output_dir, filename)
                flipped_img.save(output_path)

                print(f"Flipped and saved: {filename}")
            except Exception as e:
                print(f"Error processing {filename}: {e}")

# Input and output directories
input_directory = r"C:\Users\Mypc\OneDrive\Desktop\evaluation2\image\char2"
output_directory = r"C:\Users\Mypc\OneDrive\Desktop\evaluation2\image\char2_left"

# Flip the images
flip_image_left_right(input_directory, output_directory) 