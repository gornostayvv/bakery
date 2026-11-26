import type { Product } from '../types';

interface ProductCardProps {
    product: Product;
}

function ProductCard({ product }: ProductCardProps) {
    return (
        <div className="product-card">
            <h2>{product.name}</h2>
            <p>Цена: {product.price} руб.</p>
            <p>В наличии: {product.quantity} шт.</p>
            <p>Срок годности: {product.selfLifeDays} дней</p>
        </div>
    );
}

export default ProductCard;